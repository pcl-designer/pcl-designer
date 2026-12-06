"""
Input validation for the /api/optimize endpoint.

Returns a clean dict ready for runner.write_inputs(), or raises ValidationError
with a human-readable message that the frontend can display verbatim.
"""

from __future__ import annotations

import math
import random
from typing import Any


class ValidationError(Exception):
    """Raised when the incoming JSON payload fails validation."""


# Copula families accepted by the optimizer's copula_type key.
COPULA_FAMILIES = {0: "Frank", 1: "Clayton"}

# The Clayton generator raises cumulative probabilities to the power -lambda,
# which overflows for very small probabilities once lambda is large. lambda = 30
# already corresponds to Kendall's tau = 0.9375, far beyond the within-block
# dependence of practical split-plot experiments.
CLAYTON_LAMBDA_MAX = 30.0


def _as_int(value: Any, name: str, minimum: int | None = None) -> int:
    try:
        iv = int(value)
    except (TypeError, ValueError):
        raise ValidationError(f"{name} must be an integer (got: {value!r}).")
    if minimum is not None and iv < minimum:
        raise ValidationError(f"{name} must be at least {minimum} (got: {iv}).")
    return iv


def _as_float(value: Any, name: str, minimum: float | None = None) -> float:
    try:
        fv = float(value)
    except (TypeError, ValueError):
        raise ValidationError(f"{name} must be a number (got: {value!r}).")
    if minimum is not None and fv <= minimum:
        raise ValidationError(f"{name} must be greater than {minimum} (got: {fv}).")
    return fv


def _as_level_set(value: Any, name: str) -> list[float]:
    if not isinstance(value, list):
        raise ValidationError(f"{name} must be a list of numbers (got: {type(value).__name__}).")
    if len(value) < 2:
        raise ValidationError(f"{name} must have at least 2 levels (got: {len(value)}).")
    out = []
    for i, v in enumerate(value):
        try:
            out.append(float(v))
        except (TypeError, ValueError):
            raise ValidationError(f"{name}[{i}] must be a number (got: {v!r}).")
    return out


def _identity_matrix(p: int, scale: float = 1.0) -> list[list[float]]:
    return [[scale if i == j else 0.0 for j in range(p)] for i in range(p)]


# --------------------------------------------------------------------------
# Term-label helpers (single source of truth for column headers in the UI)
# --------------------------------------------------------------------------

def factor_label(idx1: int, num_wp_factors: int, num_sp_factors: int,
                 plain: bool = False) -> str:
    """
    Map a 1-indexed factor number to its display label.

    The form lists WP factors first, then SP factors, so factor 1 is WP1,
    factor (num_wp + 1) is SP1, etc. If idx1 is out of range, falls back
    to `F{idx1}` so the label is at least unambiguous.
    """
    if idx1 < 1:
        return f"F{idx1}"
    if plain:
        # Completely randomized designs have no whole plots: X1, X2, ...
        return f"X{idx1}" if idx1 <= num_wp_factors + num_sp_factors else f"F{idx1}"
    if idx1 <= num_wp_factors:
        return f"WP{idx1}"
    if idx1 <= num_wp_factors + num_sp_factors:
        return f"SP{idx1 - num_wp_factors}"
    return f"F{idx1}"


def model_term_labels(
    model_terms: list[list[int]],
    num_wp_factors: int,
    num_sp_factors: int,
    plain: bool = False,
) -> list[str]:
    """
    Compute human-readable labels for every model term, in order.

    Main-effect terms (single factor) → `WP1`, `SP2`, etc.
    Interaction terms (>1 factors) → factors joined by `·`, e.g. `WP1·SP1`.
    Higher-order interactions extend naturally: `WP1·SP1·SP2`.
    A factor repeated within a term is shown as a power: `[1, 1]` → `WP1²`,
    `[1, 1, 2]` → `WP1²·SP1`. Factors keep their order of first appearance.
    """
    sup = {2: "²", 3: "³"}
    labels: list[str] = []
    for term in model_terms:
        counts: dict[int, int] = {}
        for i in term:
            counts[i] = counts.get(i, 0) + 1
        parts = []
        for i, k in counts.items():
            lab = factor_label(i, num_wp_factors, num_sp_factors, plain)
            parts.append(lab if k == 1 else lab + sup.get(k, f"^{k}"))
        labels.append("·".join(parts))
    return labels


def _validate_start_design(
    raw: Any,
    n_sizes: list[int],
    wp_levels: list[list[float]],
    sp_levels: list[list[float]],
) -> list[list[float]] | None:
    """
    Optional warm-start design. One row per run (rows grouped by
    whole plot), one column per factor in factor order (whole-plot factors
    first, then sub-plot factors), in factor levels. It replaces the random
    starting design of restart 1 of the coordinate-exchange search.
    """
    if raw is None:
        return None
    n_runs = sum(n_sizes)
    w, s = len(wp_levels), len(sp_levels)
    if not isinstance(raw, list) or len(raw) != n_runs:
        raise ValidationError(
            f"start_design must have one row per run ({n_runs} rows; got "
            f"{len(raw) if isinstance(raw, list) else 'N/A'})."
        )
    rows: list[list[float]] = []
    for r, row in enumerate(raw):
        if not isinstance(row, list) or len(row) != w + s:
            raise ValidationError(
                f"start_design[{r}] must list one level per factor ({w + s} values)."
            )
        vals = [_as_float(v, f"start_design[{r}][{c}]") for c, v in enumerate(row)]
        for c, v in enumerate(vals):
            levels = wp_levels[c] if c < w else sp_levels[c - w]
            if not any(abs(v - lv) < 1e-9 for lv in levels):
                raise ValidationError(
                    f"start_design[{r}][{c}] = {v:g} is not a level of factor "
                    f"{factor_label(c + 1, w, s)}."
                )
        rows.append(vals)
    start = 0
    for b, nb in enumerate(n_sizes):
        for r in range(start, start + nb):
            if any(abs(rows[r][c] - rows[start][c]) > 1e-9 for c in range(w)):
                raise ValidationError(
                    f"start_design: whole-plot factor levels must be constant within "
                    f"whole plot {b + 1} (rows {start + 1}-{start + nb})."
                )
        start += nb
    return rows


EVAL_METHODS = ("copula_pcl", "glmm_exact", "lmm", "indep_glm")

# Criteria whose coefficients are population-averaged (marginal models). The exact
# GLMM has conditional coefficients; the LMM uses no prior.
MARGINAL_METHODS = ("copula_pcl", "indep_glm")
CONDITIONAL_METHODS = ("glmm_exact",)
PRIOR_SCALES = ("conditional", "population_averaged")


def pa_constant(sigma2: float) -> float:
    """Zeger, Liang and Albert (1988): population-averaged effects are about
    c = (1 + 0.346 sigma^2)^(-1/2) times the conditional ones."""
    return (1.0 + 0.346 * sigma2) ** -0.5


def map_prior_to_pa(mean: list[float], cov: list[list[float]], K: int, sigma2: float):
    """Map a gap-coordinate prior N(mu, Sigma) on the conditional scale to the
    population-averaged scale: theta_PA = D theta + d with
    D = diag(c, 1_{K-2}, c 1_q) and d = (0, log(c) 1_{K-2}, 0_q), so the mapped
    prior is N(D mu + d, D Sigma D). Returns (mean, cov, c)."""
    c = pa_constant(sigma2)
    p = len(mean)
    D = [c] + [1.0] * (K - 2) + [c] * (p - (K - 1))
    d = [0.0] + [math.log(c)] * (K - 2) + [0.0] * (p - (K - 1))
    mean_pa = [D[i] * mean[i] + d[i] for i in range(p)]
    cov_pa = [[D[i] * cov[i][j] * D[j] for j in range(p)] for i in range(p)]
    return mean_pa, cov_pa, c


def map_prior_to_conditional(mean: list[float], cov: list[list[float]], K: int, sigma2: float):
    """Inverse of map_prior_to_pa: a gap-coordinate prior N(mu, Sigma) on the
    population-averaged scale becomes N(D^-1 (mu - d), D^-1 Sigma D^-1) on the
    conditional scale of the exact GLMM. Returns (mean, cov, c)."""
    c = pa_constant(sigma2)
    p = len(mean)
    D = [c] + [1.0] * (K - 2) + [c] * (p - (K - 1))
    d = [0.0] + [math.log(c)] * (K - 2) + [0.0] * (p - (K - 1))
    mean_c = [(mean[i] - d[i]) / D[i] for i in range(p)]
    cov_c = [[cov[i][j] / (D[i] * D[j]) for j in range(p)] for i in range(p)]
    return mean_c, cov_c, c


def _as_bool(value: Any, name: str) -> bool:
    if isinstance(value, bool):
        return value
    if isinstance(value, (int, float)) and value in (0, 1):
        return bool(value)
    if isinstance(value, str) and value.strip().lower() in ("true", "1", "yes", "on"):
        return True
    if isinstance(value, str) and value.strip().lower() in ("false", "0", "no", "off"):
        return False
    raise ValidationError(f"{name} must be true or false (got: {value!r}).")


# --------------------------------------------------------------------------
# Public entry point
# --------------------------------------------------------------------------

STRUCTURES = ("split_plot", "completely_randomized")
CRD_METHODS = ("indep_glm", "lmm")


def validate_payload(payload: dict[str, Any] | None) -> dict[str, Any]:
    """
    Validate a request for either design structure.

    structure = "split_plot" (the default) is described in _validate_split_plot.
    structure = "completely_randomized" designs N independent runs: the factors
    go in sp_levels (or levels), wp_levels must be empty, and eval_method is
    "indep_glm" (the ordinal GLM, the default) or "lmm" (the linear model). The
    request is passed to the engine as two internal blocks of floor(N/2) and
    ceil(N/2) runs with swap moves off, the prior used as given (no random
    effect, so no conditional/population-averaged distinction) and, for the
    linear model, gamma = 0. The block split does not affect either criterion,
    which sums over independent runs. A randomized run order, fixed by the
    seed, is returned in run_order.
    """
    if not isinstance(payload, dict):
        raise ValidationError("Request body must be a JSON object.")
    structure = str(payload.get("structure", "split_plot")).strip().lower().replace("-", "_")
    if structure not in STRUCTURES:
        raise ValidationError(
            f"structure must be 'split_plot' or 'completely_randomized' (got: {payload.get('structure')!r})."
        )
    if structure == "split_plot":
        params = _validate_split_plot(payload)
        params["structure"] = "split_plot"
        params["N"] = sum(params["n_sizes"])
        params["run_order"] = None
        return params

    N = _as_int(payload.get("N"), "N (number of runs)", minimum=4)
    if payload.get("wp_levels"):
        raise ValidationError(
            "A completely randomized design has no whole-plot factors. "
            "List every factor in sp_levels (or levels)."
        )
    eval_method = str(payload.get("eval_method", "indep_glm"))
    if eval_method not in CRD_METHODS:
        raise ValidationError(
            "A completely randomized design uses eval_method 'indep_glm' (ordinal GLM) or "
            f"'lmm' (linear model); got {eval_method!r}. The PCL surrogate and the exact GLMM "
            "model whole-plot correlation and need the split-plot structure."
        )
    inner = dict(payload)
    inner.update({
        "m": 2,
        "n": [N // 2, N - N // 2],
        "wp_levels": [],
        "sp_levels": payload.get("sp_levels", payload.get("levels", [])),
        "eval_method": eval_method,
        "swap_moves": False,
        "prior_scale": "population_averaged" if eval_method in MARGINAL_METHODS else "conditional",
        "lmm_gamma": 0.0,
    })
    inner.pop("pa_mapping", None)
    params = _validate_split_plot(inner)
    params["structure"] = "completely_randomized"
    params["N"] = N
    params["prior_scale"] = "as_given"
    params["term_labels"] = model_term_labels(params["model_terms"], 0, params["num_sp_factors"], plain=True)
    rng = random.Random(params["seed"])
    params["run_order"] = rng.sample(range(1, N + 1), N)
    return params


def _validate_split_plot(payload: dict[str, Any] | None) -> dict[str, Any]:
    """
    Validate and normalize the JSON request body.

    Required keys: m, n, K, wp_levels, sp_levels, model_terms.
    Optional keys with defaults: sigma2_fixed, lambda_fixed, seed,
                                  copula_type, eval_method, crit_mode,
                                  prior_mean, prior_cov, timeout_sec, num_starts,
                                  quadrature, gjs_radii, gjs_rotations,
                                  start_design, warm_start, lmm_gamma, lmm_starts,
                                  swap_moves, prior_scale (pa_mapping accepted
                                  for backward compatibility).
    """
    if not isinstance(payload, dict):
        raise ValidationError("Request body must be a JSON object.")

    # --- Core dimensions ---
    m = _as_int(payload.get("m"), "m (number of whole plots)", minimum=2)
    K = _as_int(payload.get("K"), "K (ordinal categories)", minimum=2)

    n_raw = payload.get("n")
    if isinstance(n_raw, list):
        if len(n_raw) != m:
            raise ValidationError(
                f"n (block sizes vector) must have length {m} (the value of m); got {len(n_raw)}."
            )
        n_sizes = [_as_int(v, f"n[{i}]", minimum=2) for i, v in enumerate(n_raw)]
    else:
        n_scalar = _as_int(n_raw, "n (block size)", minimum=2)
        n_sizes = [n_scalar] * m

    # --- Factors ---
    wp_levels_raw = payload.get("wp_levels", [])
    sp_levels_raw = payload.get("sp_levels", [])
    if not isinstance(wp_levels_raw, list):
        raise ValidationError("wp_levels must be a list of level-set lists.")
    if not isinstance(sp_levels_raw, list):
        raise ValidationError("sp_levels must be a list of level-set lists.")
    if not wp_levels_raw and not sp_levels_raw:
        raise ValidationError("At least one factor (whole-plot or sub-plot) must be defined.")

    wp_levels = [_as_level_set(ls, f"wp_levels[{i}]") for i, ls in enumerate(wp_levels_raw)]
    sp_levels = [_as_level_set(ls, f"sp_levels[{i}]") for i, ls in enumerate(sp_levels_raw)]
    num_factors = len(wp_levels) + len(sp_levels)

    # --- Model terms ---
    model_terms_raw = payload.get("model_terms")
    if not isinstance(model_terms_raw, list) or not model_terms_raw:
        raise ValidationError("model_terms must be a non-empty list of term lists.")
    model_terms: list[list[int]] = []
    for i, term in enumerate(model_terms_raw):
        if not isinstance(term, list) or not term:
            raise ValidationError(
                f"model_terms[{i}] must be a non-empty list of factor indices (got: {term!r})."
            )
        normalized = []
        for j, idx in enumerate(term):
            iv = _as_int(idx, f"model_terms[{i}][{j}]", minimum=1)
            if iv > num_factors:
                raise ValidationError(
                    f"model_terms[{i}][{j}] = {iv} references factor index outside "
                    f"the declared {num_factors} factors ({len(wp_levels)} WP + {len(sp_levels)} SP)."
                )
            normalized.append(iv)
        all_levels = wp_levels + sp_levels
        for f in sorted(set(normalized)):
            power = normalized.count(f)
            n_distinct = len(set(all_levels[f - 1]))
            if power >= n_distinct:
                fl = factor_label(f, len(wp_levels), len(sp_levels))
                raise ValidationError(
                    f"model_terms[{i}] raises factor {f} ({fl}) to power {power}, but {fl} has "
                    f"only {n_distinct} distinct levels. A power-{power} term needs at least "
                    f"{power + 1} levels (for a quadratic term, e.g. -1, 0, 1); otherwise it is "
                    "confounded with lower-order terms and the information matrix is singular."
                )
        model_terms.append(normalized)

    # Every method needs the model matrix [1, X] (intercept or cutpoints plus one
    # column per term) to have full column rank, so at least len(model_terms) + 1
    # runs. With fewer, the engine's small ridge still returns a finite but
    # meaningless criterion, so reject the request here.
    n_runs = sum(n_sizes)
    if n_runs < len(model_terms) + 1:
        raise ValidationError(
            f"The design has {n_runs} runs, but the model has {len(model_terms)} terms plus an "
            f"intercept (cutpoints for the ordinal methods), so it needs at least "
            f"{len(model_terms) + 1} runs to estimate every term. Add runs or remove terms."
        )

    # --- Scalar parameters (with paper defaults) ---
    sigma2_fixed = _as_float(payload.get("sigma2_fixed", 2.5), "sigma2_fixed", minimum=0.0)
    lambda_fixed = _as_float(payload.get("lambda_fixed", 3.0), "lambda_fixed", minimum=0.0)
    seed = _as_int(payload.get("seed", random.randint(1, 2**31 - 1)), "seed", minimum=1)
    copula_type = _as_int(payload.get("copula_type", 0), "copula_type", minimum=0)
    if copula_type not in COPULA_FAMILIES:
        raise ValidationError(
            "copula_type must be 0 (Frank) or 1 (Clayton) "
            f"(got: {copula_type})."
        )

    # --- Method strings (whitelist) ---
    # lmm: D-optimal design for a normal linear mixed model (pure Python, no
    # prior, no binary). copula_pcl: PCL surrogate. glmm_exact: exact GLMM.
    # indep_glm: cumulative-logit model ignoring the whole-plot correlation.
    eval_method = str(payload.get("eval_method", "copula_pcl"))
    if eval_method not in EVAL_METHODS:
        raise ValidationError(
            "eval_method must be one of: " + ", ".join(EVAL_METHODS)
            + f" (got: {eval_method!r})."
        )
    if (
        eval_method == "copula_pcl"
        and copula_type == 1
        and lambda_fixed > CLAYTON_LAMBDA_MAX
    ):
        raise ValidationError(
            f"lambda_fixed must be at most {CLAYTON_LAMBDA_MAX:g} for the Clayton copula "
            f"(got: {lambda_fixed:g}). Larger values imply Kendall's tau above "
            f"{CLAYTON_LAMBDA_MAX / (CLAYTON_LAMBDA_MAX + 2):.3f} and overflow the "
            "Clayton generator at small cumulative probabilities."
        )
    crit_mode = str(payload.get("crit_mode", "average"))
    if crit_mode not in {"average", "minimax"}:
        raise ValidationError(
            f"crit_mode must be one of: average, minimax (got: {crit_mode!r})."
        )

    # --- Prior (defaults to baseline used in the paper) ---
    # Dimension: (K - 1) cutpoint params + one slope per model term.
    p_dim = (K - 1) + len(model_terms)
    # The linear mixed model uses no prior, so any prior sent with it is ignored.
    uses_prior = eval_method != "lmm"

    prior_mean_raw = payload.get("prior_mean") if uses_prior else None
    if prior_mean_raw is None:
        prior_mean = [0.0] * p_dim
    else:
        if not isinstance(prior_mean_raw, list) or len(prior_mean_raw) != p_dim:
            raise ValidationError(
                f"prior_mean must be a list of length {p_dim} = (K-1) + len(model_terms) "
                f"(got length {len(prior_mean_raw) if isinstance(prior_mean_raw, list) else 'N/A'})."
            )
        prior_mean = [_as_float(v, f"prior_mean[{i}]") for i, v in enumerate(prior_mean_raw)]

    prior_cov_raw = payload.get("prior_cov") if uses_prior else None
    if prior_cov_raw is None:
        prior_cov = _identity_matrix(p_dim, scale=0.25)
    else:
        if (
            not isinstance(prior_cov_raw, list)
            or len(prior_cov_raw) != p_dim
            or any(not isinstance(r, list) or len(r) != p_dim for r in prior_cov_raw)
        ):
            raise ValidationError(
                f"prior_cov must be a {p_dim}x{p_dim} matrix (nested lists)."
            )
        prior_cov = [
            [_as_float(v, f"prior_cov[{i}][{j}]") for j, v in enumerate(row)]
            for i, row in enumerate(prior_cov_raw)
        ]

    timeout_sec = _as_float(payload.get("timeout_sec", 600.0), "timeout_sec", minimum=0.0)

    num_starts = _as_int(payload.get("num_starts", 15), "num_starts (CE restarts)", minimum=1)
    if num_starts > 1024:
        raise ValidationError("num_starts must be at most 1024.")

    # Prior integration rule. "axial" (2p nodes, the default) or "gjs" (Gotwalt, Jones and Steinberg 2009:
    # center point plus gjs_radii radii, each a randomly rotated extended
    # simplex, gjs_rotations rotations per radius).
    quadrature = str(payload.get("quadrature", "axial")).strip().lower()
    if quadrature not in ("axial", "gjs"):
        raise ValidationError("quadrature must be 'axial' or 'gjs'.")
    gjs_radii = _as_int(payload.get("gjs_radii", 2), "gjs_radii", minimum=1)
    if gjs_radii > 9:
        raise ValidationError("gjs_radii must be at most 9.")
    gjs_rotations = _as_int(payload.get("gjs_rotations", 1), "gjs_rotations", minimum=1)
    if gjs_rotations > 99:
        raise ValidationError("gjs_rotations must be at most 99.")
    if quadrature == "gjs":
        quad_nodes = 1 + gjs_radii * gjs_rotations * (p_dim + 1) * (p_dim + 2)
    else:
        quad_nodes = 2 * p_dim

    start_design = _validate_start_design(
        payload.get("start_design"), n_sizes, wp_levels, sp_levels
    )

    # Optional linear-mixed-model warm start: the runner builds an LMM
    # D-optimal split-plot design and uses it as the starting design of
    # restart 1. gamma defaults to sigma2_fixed / (pi^2 / 3).
    warm_start = payload.get("warm_start")
    if warm_start in (None, "", "none", False):
        warm_start = None
    elif str(warm_start).strip().lower() == "lmm":
        warm_start = "lmm"
    else:
        raise ValidationError("warm_start must be 'lmm' or omitted.")
    if warm_start == "lmm" and eval_method == "lmm":
        raise ValidationError(
            "warm_start = 'lmm' applies to the ordinal methods; with eval_method = 'lmm' "
            "the LMM design is the result."
        )
    if warm_start == "lmm" and start_design is not None:
        raise ValidationError(
            "Give either start_design or warm_start = 'lmm', not both."
        )
    lmm_gamma_raw = payload.get("lmm_gamma")
    if lmm_gamma_raw in (None, ""):
        lmm_gamma = sigma2_fixed / (math.pi ** 2 / 3.0)
    else:
        lmm_gamma = _as_float(lmm_gamma_raw, "lmm_gamma")
        if lmm_gamma < 0:
            raise ValidationError(f"lmm_gamma must be nonnegative (got: {lmm_gamma}).")
    lmm_starts = _as_int(payload.get("lmm_starts", 100), "lmm_starts", minimum=1)
    if lmm_starts > 10000:
        raise ValidationError("lmm_starts must be at most 10000.")

    # Prior scale. prior_scale says which coefficients the prior describes:
    # "conditional" (the exact GLMM's, the default) or "population_averaged" (the
    # marginal criteria's). The prior is mapped only when it and the criterion are
    # on different scales: forward for a conditional prior with PCL or the
    # independence GLM, inverse for a population-averaged prior with the exact GLMM.
    # Legacy payloads: pa_mapping = false with a marginal method meant the prior was
    # already population-averaged.
    if "prior_scale" in payload:
        prior_scale = str(payload["prior_scale"]).strip().lower().replace("-", "_")
        if prior_scale not in PRIOR_SCALES:
            raise ValidationError(
                "prior_scale must be 'conditional' or 'population_averaged' "
                f"(got: {payload['prior_scale']!r})."
            )
    else:
        pa_requested = _as_bool(payload.get("pa_mapping", True), "pa_mapping")
        prior_scale = ("population_averaged"
                       if (not pa_requested and eval_method in MARGINAL_METHODS)
                       else "conditional")
    if prior_scale == "conditional" and eval_method in MARGINAL_METHODS:
        prior_mapping = "to_population_averaged"
        prior_mean_eval, prior_cov_eval, pa_c = map_prior_to_pa(prior_mean, prior_cov, K, sigma2_fixed)
    elif prior_scale == "population_averaged" and eval_method in CONDITIONAL_METHODS:
        prior_mapping = "to_conditional"
        prior_mean_eval, prior_cov_eval, pa_c = map_prior_to_conditional(prior_mean, prior_cov, K, sigma2_fixed)
    else:
        prior_mapping = "none"
        prior_mean_eval, prior_cov_eval, pa_c = prior_mean, prior_cov, None
    pa_mapping = prior_mapping == "to_population_averaged"

    # Search moves: coordinate exchange alone (False) or followed by sub-plot
    # and whole-plot swap passes (True, the default).
    swap_moves = _as_bool(payload.get("swap_moves", True), "swap_moves")

    term_labels = model_term_labels(model_terms, len(wp_levels), len(sp_levels))

    # Indices (0-based, into the binary's output columns) of terms that
    # are main effects — i.e., terms involving exactly one factor. These
    # are the columns a practitioner needs to actually run the experiment;
    # the remaining columns (interactions) are derivable products.
    main_effect_term_indices = [
        i for i, term in enumerate(model_terms) if len(term) == 1
    ]

    return {
        "m": m,
        "K": K,
        "n_sizes": n_sizes,
        "wp_levels": wp_levels,
        "sp_levels": sp_levels,
        "model_terms": model_terms,
        "term_labels": term_labels,
        "main_effect_term_indices": main_effect_term_indices,
        "sigma2_fixed": sigma2_fixed,
        "lambda_fixed": lambda_fixed,
        "seed": seed,
        "copula_type": copula_type,
        "copula_family": COPULA_FAMILIES[copula_type],
        "eval_method": eval_method,
        "crit_mode": crit_mode,
        "prior_mean": prior_mean,
        "prior_cov": prior_cov,
        "prior_scale": prior_scale,
        "prior_mapping": prior_mapping,
        "pa_mapping": pa_mapping,
        "pa_constant": pa_c,
        "prior_mean_eval": prior_mean_eval,
        "prior_cov_eval": prior_cov_eval,
        "timeout_sec": timeout_sec,
        "num_starts": num_starts,
        "quadrature": quadrature,
        "gjs_radii": gjs_radii,
        "gjs_rotations": gjs_rotations,
        "quad_nodes": quad_nodes,
        "start_design": start_design,
        "warm_start": warm_start,
        "lmm_gamma": lmm_gamma,
        "lmm_starts": lmm_starts,
        "swap_moves": swap_moves,
        "num_factors": num_factors,
        "num_wp_factors": len(wp_levels),
        "num_sp_factors": len(sp_levels),
        "p_dim": p_dim,
    }
