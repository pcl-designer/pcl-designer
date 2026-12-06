"""
Linear-mixed-model (LMM) design, used as a design method in its own right
(eval_method = "lmm") and as a warm start for the ordinal searches.

Builds a D-optimal split-plot design for a normal response with a shared
whole-plot random effect, Var(y_i) proportional to V = I + gamma * J, and an
intercept, by coordinate exchange over the same candidate whole-plot and
sub-plot level combinations the optimizer uses. The fixed-effect information
sum_i X_i' V^{-1} X_i does not depend on the regression coefficients, so no
prior and no quadrature are needed and the search takes seconds.

When the coefficient prior is centered at zero the ordinal information about
beta has the same form as this LMM information, and an LMM design is close to
optimal. When the prior mean is away from zero it is a good starting design
for the ordinal search. The optimizer uses it as the starting design of
restart 1 (start_design.csv).

Pure Python (no NumPy), so the bundled application needs no extra packages.
"""

from __future__ import annotations

import math
import random
from typing import Any

RIDGE = 1e-4          # matches the optimizer's ridge on the information matrix
LOGISTIC_VAR = math.pi ** 2 / 3.0


def default_gamma(sigma2: float) -> float:
    """Whole-plot-to-residual variance ratio on the latent logistic scale."""
    return sigma2 / LOGISTIC_VAR


def _combos(level_sets: list[list[float]]) -> list[tuple[float, ...]]:
    """All level combinations; the first factor varies fastest (optimizer order)."""
    if not level_sets:
        return [()]
    total = 1
    for ls in level_sets:
        total *= len(ls)
    out = []
    for i in range(total):
        tmp, row = i, []
        for ls in level_sets:
            row.append(ls[tmp % len(ls)])
            tmp //= len(ls)
        out.append(tuple(row))
    return out


def _model_row(levels: tuple[float, ...], model_terms: list[list[int]], intercept: bool) -> list[float]:
    row = [1.0] if intercept else []
    for term in model_terms:
        v = 1.0
        for f in term:                 # 1-based factor index, WP factors first
            v *= levels[f - 1]
        row.append(v)
    return row


def _logdet(A: list[list[float]]) -> float:
    """log det of a symmetric matrix via Cholesky; -inf if not positive definite."""
    n = len(A)
    L = [[0.0] * n for _ in range(n)]
    s = 0.0
    for j in range(n):
        Lj = L[j]
        d = A[j][j] - sum(x * x for x in Lj[:j])
        if d <= 1e-300:
            return -math.inf
        dj = math.sqrt(d)
        Lj[j] = dj
        s += math.log(dj)
        for i in range(j + 1, n):
            Li = L[i]
            Li[j] = (A[i][j] - sum(Li[k] * Lj[k] for k in range(j))) / dj
    return 2.0 * s


def _block_info(rows: list[list[float]], gamma: float) -> list[list[float]]:
    """X'V^{-1}X for one whole plot, V = I + gamma J (Sherman-Morrison)."""
    nb, qc = len(rows), len(rows[0])
    a = gamma / (1.0 + gamma * nb)
    cs = [sum(r[k] for r in rows) for k in range(qc)]
    return [[sum(r[i] * r[j] for r in rows) - a * cs[i] * cs[j] for j in range(qc)] for i in range(qc)]


def _total_logdet(total: list[list[float]]) -> float:
    qc = len(total)
    return _logdet([[total[i][j] + (RIDGE if i == j else 0.0) for j in range(qc)] for i in range(qc)])


def lmm_criterion(design: list[list[float]], n_sizes: list[int], model_terms: list[list[int]],
                  gamma: float, intercept: bool = True) -> float:
    """log det of the LMM information (plus ridge) of a design given as factor-level rows."""
    total, r0 = None, 0
    for nb in n_sizes:
        rows = [_model_row(tuple(design[r0 + k]), model_terms, intercept) for k in range(nb)]
        B = _block_info(rows, gamma)
        total = B if total is None else [[total[i][j] + B[i][j] for j in range(len(B))] for i in range(len(B))]
        r0 += nb
    return _total_logdet(total)


def lmm_design(n_sizes: list[int], wp_levels: list[list[float]], sp_levels: list[list[float]],
               model_terms: list[list[int]], gamma: float, num_starts: int = 20,
               seed: int = 1, intercept: bool = True, max_iter: int = 120,
               swaps: bool = True) -> dict[str, Any]:
    """
    Coordinate-exchange search for the LMM D-optimal split-plot design. With
    swaps=True each coordinate pass is followed by a pass of sub-plot swaps
    (the sub-plot settings of two runs in different whole plots) and a pass of
    whole-plot swaps (the settings of two whole plots), as in the optimizer's
    swap_moves option, repeated until no move improves the criterion.

    Returns {"design": rows of factor levels (WP factors then SP factors,
    grouped by whole plot), "criterion": log det, "gamma": gamma}.
    """
    if gamma < 0:
        raise ValueError("gamma must be nonnegative.")
    wp_c, sp_c = _combos(wp_levels), _combos(sp_levels)
    m, N = len(n_sizes), sum(n_sizes)
    starts = []
    r0 = 0
    for nb in n_sizes:
        starts.append(r0)
        r0 += nb
    cache: dict[tuple[int, int], list[float]] = {}

    def mrow(w: int, s: int) -> list[float]:
        key = (w, s)
        if key not in cache:
            cache[key] = _model_row(wp_c[w] + sp_c[s], model_terms, intercept)
        return cache[key]

    def binfo(b: int, wi: list[int], si: list[int]) -> list[list[float]]:
        return _block_info([mrow(wi[b], si[starts[b] + k]) for k in range(n_sizes[b])], gamma)

    rng = random.Random(seed)
    best = (-math.inf, None, None)
    for _ in range(num_starts):
        wi = [rng.randrange(len(wp_c)) for _ in range(m)]
        si = [rng.randrange(len(sp_c)) for _ in range(N)]
        blocks = [binfo(b, wi, si) for b in range(m)]
        qc = len(blocks[0])
        total = [[sum(B[i][j] for B in blocks) for j in range(qc)] for i in range(qc)]
        cur = _total_logdet(total)
        block_of = [b for b in range(m) for _ in range(n_sizes[b])]

        def trial(b: int, newB: list[list[float]]) -> tuple[float, list[list[float]]]:
            oldB = blocks[b]
            t = [[total[i][j] - oldB[i][j] + newB[i][j] for j in range(qc)] for i in range(qc)]
            return _total_logdet(t), t

        def swap_pass() -> bool:
            # Exchange the sub-plot settings of two runs in different whole
            # plots. Coordinate exchange changes one run at a time and so
            # cannot make this move without passing through a worse design.
            nonlocal total, cur
            moved = False
            for u in range(N):
                for v in range(u + 1, N):
                    bu, bv = block_of[u], block_of[v]
                    if bu == bv or si[u] == si[v]:
                        continue
                    si[u], si[v] = si[v], si[u]
                    nu, nv = binfo(bu, wi, si), binfo(bv, wi, si)
                    t = [[total[i][j] - blocks[bu][i][j] - blocks[bv][i][j] + nu[i][j] + nv[i][j]
                          for j in range(qc)] for i in range(qc)]
                    c = _total_logdet(t)
                    if c > cur + 1e-9:
                        blocks[bu], blocks[bv], total, cur, moved = nu, nv, t, c, True
                    else:
                        si[u], si[v] = si[v], si[u]
            # Exchange the whole-plot settings of two whole plots. The runs of
            # each whole plot keep their sub-plot settings.
            for a in range(m):
                for b2 in range(a + 1, m):
                    if wi[a] == wi[b2]:
                        continue
                    wi[a], wi[b2] = wi[b2], wi[a]
                    na, nb = binfo(a, wi, si), binfo(b2, wi, si)
                    t = [[total[i][j] - blocks[a][i][j] - blocks[b2][i][j] + na[i][j] + nb[i][j]
                          for j in range(qc)] for i in range(qc)]
                    c = _total_logdet(t)
                    if c > cur + 1e-9:
                        blocks[a], blocks[b2], total, cur, moved = na, nb, t, c, True
                    else:
                        wi[a], wi[b2] = wi[b2], wi[a]
            return moved

        for _it in range(max_iter):
            improved = False
            for v in range(m + N):
                if v < m:
                    b, arr, idx, nval = v, wi, v, len(wp_c)
                else:
                    b, arr, idx, nval = block_of[v - m], si, v - m, len(sp_c)
                orig = arr[idx]
                best_v, best_c, best_t, best_B = orig, cur, None, None
                for val in range(nval):
                    if val == orig:
                        continue
                    arr[idx] = val
                    newB = binfo(b, wi, si)
                    c, t = trial(b, newB)
                    if c > best_c + 1e-9:
                        best_v, best_c, best_t, best_B = val, c, t, newB
                arr[idx] = best_v
                if best_v != orig:
                    blocks[b], total, cur, improved = best_B, best_t, best_c, True
            if swaps and swap_pass():
                improved = True
            if not improved:
                break
        if cur > best[0]:
            best = (cur, list(wi), list(si))

    crit, wi, si = best
    design = []
    for b in range(m):
        for k in range(n_sizes[b]):
            design.append(list(wp_c[wi[b]] + sp_c[si[starts[b] + k]]))
    return {"design": design, "criterion": crit, "gamma": gamma}


def model_matrix(design: list[list[float]], model_terms: list[list[int]]) -> list[list[float]]:
    """Model-term columns (no intercept) of a design given as factor-level rows,
    in the same layout as the optimizer's OptimalDesign_Output.csv."""
    return [_model_row(tuple(r), model_terms, False) for r in design]
