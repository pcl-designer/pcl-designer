"""Smoke tests for validation.py — bounds, types, sensible defaults."""

import pytest

from pcl_designer.validation import (
    factor_label,
    model_term_labels,
    validate_payload,
    ValidationError,
)


def _baseline_payload():
    """Minimal valid payload mirroring the paper's baseline configuration."""
    return {
        "m": 10,
        "n": 4,
        "K": 4,
        "wp_levels": [[-1, 1]],
        "sp_levels": [[-1, 1], [-1, 1]],
        "model_terms": [[1], [2], [3], [1, 2], [1, 3], [2, 3]],
    }


def test_baseline_payload_validates():
    p = validate_payload(_baseline_payload())
    assert p["m"] == 10
    assert p["K"] == 4
    assert p["n_sizes"] == [4] * 10
    assert p["num_factors"] == 3
    # Defaults
    assert p["sigma2_fixed"] == 2.5
    assert p["lambda_fixed"] == 3.0
    assert p["eval_method"] == "copula_pcl"
    assert p["crit_mode"] == "average"
    assert p["copula_type"] == 0
    # Prior auto-sized: (K-1) + len(model_terms) = 3 + 6 = 9
    assert p["p_dim"] == 9
    assert len(p["prior_mean"]) == 9
    assert len(p["prior_cov"]) == 9
    assert len(p["prior_cov"][0]) == 9
    # Default prior is mu=0, Sigma=0.25*I
    assert all(v == 0.0 for v in p["prior_mean"])
    assert p["prior_cov"][0][0] == 0.25
    assert p["prior_cov"][0][1] == 0.0


def test_m_must_be_at_least_2():
    payload = _baseline_payload() | {"m": 1}
    with pytest.raises(ValidationError, match="at least 2"):
        validate_payload(payload)


def test_n_vector_must_match_m_length():
    payload = _baseline_payload() | {"n": [4, 4, 4]}
    with pytest.raises(ValidationError, match="length 10"):
        validate_payload(payload)


def test_unequal_block_sizes_via_vector():
    payload = _baseline_payload() | {"m": 3, "n": [4, 5, 6]}
    p = validate_payload(payload)
    assert p["n_sizes"] == [4, 5, 6]


def test_unequal_block_sizes_with_practical_values():
    """Realistic case: 4 whole plots with two big and two small blocks."""
    payload = _baseline_payload() | {"m": 4, "n": [4, 4, 6, 6]}
    p = validate_payload(payload)
    assert p["n_sizes"] == [4, 4, 6, 6]
    # Total runs in the design = sum(n_sizes), not m*n_scalar.
    assert sum(p["n_sizes"]) == 20


def test_n_vector_length_mismatch_message_is_clear():
    """The error should name both expected and actual lengths."""
    payload = _baseline_payload() | {"m": 5, "n": [4, 4, 4]}
    with pytest.raises(ValidationError) as exc:
        validate_payload(payload)
    msg = str(exc.value)
    assert "length 5" in msg
    assert "3" in msg  # the actual length, somewhere in the message


def test_at_least_one_factor_required():
    payload = _baseline_payload() | {"wp_levels": [], "sp_levels": []}
    with pytest.raises(ValidationError, match="At least one factor"):
        validate_payload(payload)


def test_factor_levels_must_have_at_least_2():
    payload = _baseline_payload() | {"sp_levels": [[1]]}
    with pytest.raises(ValidationError, match="at least 2 levels"):
        validate_payload(payload)


def test_quadratic_term_accepted_for_three_level_factor():
    payload = _baseline_payload() | {
        "sp_levels": [[-1, 0, 1], [-1, 0, 1]],
        "model_terms": [[1], [2], [3], [1, 2], [1, 3], [2, 3], [2, 2], [3, 3]],
    }
    p = validate_payload(payload)
    assert p["model_terms"][-2:] == [[2, 2], [3, 3]]
    assert p["term_labels"][-2:] == ["SP1²", "SP2²"]


def test_quadratic_term_rejected_for_two_level_factor():
    payload = _baseline_payload() | {"model_terms": [[1], [2], [3], [1, 1]]}
    with pytest.raises(ValidationError, match="only 2 distinct levels"):
        validate_payload(payload)


def test_cubic_term_needs_four_levels():
    payload = _baseline_payload() | {
        "sp_levels": [[-1, 0, 1], [-1, 0, 1]],
        "model_terms": [[1], [2], [3], [2, 2, 2]],
    }
    with pytest.raises(ValidationError, match="power 3"):
        validate_payload(payload)


def test_model_term_factor_index_out_of_range():
    payload = _baseline_payload() | {"model_terms": [[5]]}
    with pytest.raises(ValidationError, match="outside the declared"):
        validate_payload(payload)


def test_invalid_eval_method_rejected():
    payload = _baseline_payload() | {"eval_method": "made_up"}
    with pytest.raises(ValidationError, match="eval_method must be"):
        validate_payload(payload)


def test_custom_seed_round_trips():
    payload = _baseline_payload() | {"seed": 8675309}
    p = validate_payload(payload)
    assert p["seed"] == 8675309


def test_empty_payload_rejected():
    with pytest.raises(ValidationError):
        validate_payload(None)
    with pytest.raises(ValidationError):
        validate_payload([])  # not a dict


# --------------------------------------------------------------------------
# Term-label helpers
# --------------------------------------------------------------------------

class TestFactorLabel:
    def test_first_wp_factor(self):
        assert factor_label(1, num_wp_factors=1, num_sp_factors=2) == "WP1"

    def test_second_wp_factor(self):
        assert factor_label(2, num_wp_factors=2, num_sp_factors=1) == "WP2"

    def test_first_sp_factor_when_one_wp(self):
        assert factor_label(2, num_wp_factors=1, num_sp_factors=2) == "SP1"

    def test_first_sp_factor_when_no_wp(self):
        assert factor_label(1, num_wp_factors=0, num_sp_factors=3) == "SP1"

    def test_second_sp_factor(self):
        assert factor_label(3, num_wp_factors=1, num_sp_factors=2) == "SP2"

    def test_only_wp_factors(self):
        # No SP factors → factor 3 is WP3 (not falling through).
        assert factor_label(3, num_wp_factors=3, num_sp_factors=0) == "WP3"

    def test_out_of_range_index(self):
        # Defensive fallback: index past the declared factor count.
        assert factor_label(99, num_wp_factors=1, num_sp_factors=2) == "F99"

    def test_zero_or_negative_index(self):
        # Defensive fallback: invalid 1-indexed value.
        assert factor_label(0, num_wp_factors=1, num_sp_factors=2) == "F0"
        assert factor_label(-1, num_wp_factors=1, num_sp_factors=2) == "F-1"


class TestModelTermLabels:
    def test_baseline_me_plus_2fi(self):
        """3 factors (1 WP + 2 SP), main effects plus all 2FIs."""
        terms = [[1], [2], [3], [1, 2], [1, 3], [2, 3]]
        labels = model_term_labels(terms, num_wp_factors=1, num_sp_factors=2)
        assert labels == [
            "WP1", "SP1", "SP2",
            "WP1·SP1", "WP1·SP2", "SP1·SP2",
        ]

    def test_main_effects_only(self):
        terms = [[1], [2], [3]]
        labels = model_term_labels(terms, num_wp_factors=1, num_sp_factors=2)
        assert labels == ["WP1", "SP1", "SP2"]

    def test_three_way_interaction(self):
        terms = [[1, 2, 3]]
        labels = model_term_labels(terms, num_wp_factors=1, num_sp_factors=2)
        assert labels == ["WP1·SP1·SP2"]

    def test_empty_terms_list(self):
        assert model_term_labels([], num_wp_factors=1, num_sp_factors=2) == []

    def test_quadratic_terms_shown_as_powers(self):
        terms = [[1, 1], [3, 3], [1, 1, 2], [2, 2, 2]]
        labels = model_term_labels(terms, num_wp_factors=1, num_sp_factors=2)
        assert labels == ["WP1²", "SP2²", "WP1²·SP1", "SP1³"]

    def test_all_wp_no_sp(self):
        terms = [[1], [2], [1, 2]]
        labels = model_term_labels(terms, num_wp_factors=2, num_sp_factors=0)
        assert labels == ["WP1", "WP2", "WP1·WP2"]

    def test_all_sp_no_wp(self):
        terms = [[1], [2], [1, 2]]
        labels = model_term_labels(terms, num_wp_factors=0, num_sp_factors=2)
        assert labels == ["SP1", "SP2", "SP1·SP2"]

    def test_term_order_is_preserved(self):
        """The output order must match the input order — column k ↔ term k."""
        terms = [[2, 3], [1], [1, 2]]
        labels = model_term_labels(terms, num_wp_factors=1, num_sp_factors=2)
        assert labels == ["SP1·SP2", "WP1", "WP1·SP1"]

    def test_validate_payload_includes_term_labels(self):
        """End-to-end: validate_payload echoes term_labels in the right shape."""
        payload = {
            "m": 10, "n": 4, "K": 4,
            "wp_levels": [[-1, 1]],
            "sp_levels": [[-1, 1], [-1, 1]],
            "model_terms": [[1], [2], [3], [1, 2], [1, 3], [2, 3]],
        }
        result = validate_payload(payload)
        assert result["term_labels"] == [
            "WP1", "SP1", "SP2",
            "WP1·SP1", "WP1·SP2", "SP1·SP2",
        ]
        assert result["num_wp_factors"] == 1
        assert result["num_sp_factors"] == 2


class TestMainEffectTermIndices:
    """The Run Sheet view in the UI shows only main-effect columns.
    The backend identifies them by term length == 1 and echoes the
    indices to the frontend."""

    def _base(self, terms):
        return {
            "m": 10, "n": 4, "K": 4,
            "wp_levels": [[-1, 1]],
            "sp_levels": [[-1, 1], [-1, 1]],
            "model_terms": terms,
        }

    def test_main_effects_only(self):
        result = validate_payload(self._base([[1], [2], [3]]))
        assert result["main_effect_term_indices"] == [0, 1, 2]

    def test_main_plus_2fi(self):
        """Standard ME+2FI: indices 0..2 are mains, 3..5 are interactions."""
        terms = [[1], [2], [3], [1, 2], [1, 3], [2, 3]]
        result = validate_payload(self._base(terms))
        assert result["main_effect_term_indices"] == [0, 1, 2]

    def test_interactions_only(self):
        """Edge case: no main effects in the model at all."""
        terms = [[1, 2], [1, 3], [2, 3]]
        result = validate_payload(self._base(terms))
        assert result["main_effect_term_indices"] == []

    def test_main_effects_interleaved(self):
        """Mains and interactions arbitrarily interleaved — order preserved."""
        terms = [[1, 2], [1], [2, 3], [2], [1, 2, 3], [3]]
        result = validate_payload(self._base(terms))
        # Mains are at positions 1, 3, 5
        assert result["main_effect_term_indices"] == [1, 3, 5]

    def test_three_way_not_a_main_effect(self):
        """Three-way interactions have length 3, not 1, so they're NOT mains."""
        terms = [[1], [1, 2, 3]]
        result = validate_payload(self._base(terms))
        assert result["main_effect_term_indices"] == [0]


def test_clayton_copula_accepted():
    payload = _baseline_payload()
    payload["copula_type"] = 1
    payload["lambda_fixed"] = 0.79
    p = validate_payload(payload)
    assert p["copula_type"] == 1
    assert p["copula_family"] == "Clayton"


def test_default_copula_family_is_frank():
    assert validate_payload(_baseline_payload())["copula_family"] == "Frank"


def test_unknown_copula_type_rejected():
    payload = _baseline_payload()
    payload["copula_type"] = 2
    with pytest.raises(ValidationError, match="copula_type"):
        validate_payload(payload)


def test_clayton_lambda_upper_bound():
    payload = _baseline_payload()
    payload["copula_type"] = 1
    payload["lambda_fixed"] = 30.0
    validate_payload(payload)  # boundary is allowed
    payload["lambda_fixed"] = 31.0
    with pytest.raises(ValidationError, match="Clayton"):
        validate_payload(payload)


def test_clayton_bound_ignored_when_lambda_unused():
    # The exact GLMM never reads lambda, so the Clayton bound must not block it.
    payload = _baseline_payload()
    payload["copula_type"] = 1
    payload["lambda_fixed"] = 100.0
    payload["eval_method"] = "glmm_exact"
    validate_payload(payload)


def test_lambda_must_be_positive():
    payload = _baseline_payload()
    payload["lambda_fixed"] = 0.0
    with pytest.raises(ValidationError, match="lambda_fixed"):
        validate_payload(payload)


# --------------------------------------------------------------------------
# Warm start
# --------------------------------------------------------------------------

def _start_design(m=10, n=4):
    """A valid start design for the baseline payload: 1 WP + 2 SP factors."""
    rows = []
    for b in range(m):
        wp = -1.0 if b % 2 == 0 else 1.0
        for r in range(n):
            rows.append([wp, -1.0 if r % 2 == 0 else 1.0, -1.0 if r < 2 else 1.0])
    return rows


def test_start_design_defaults_to_none():
    assert validate_payload(_baseline_payload())["start_design"] is None


def test_valid_start_design_is_accepted():
    p = validate_payload(_baseline_payload() | {"start_design": _start_design()})
    assert len(p["start_design"]) == 40
    assert p["start_design"][0] == [-1.0, -1.0, -1.0]


def test_start_design_wrong_row_count_rejected():
    with pytest.raises(ValidationError, match="one row per run"):
        validate_payload(_baseline_payload() | {"start_design": _start_design()[:39]})


def test_start_design_wrong_column_count_rejected():
    sd = [row[:2] for row in _start_design()]
    with pytest.raises(ValidationError, match="one level per factor"):
        validate_payload(_baseline_payload() | {"start_design": sd})


def test_start_design_level_not_in_level_set_rejected():
    sd = _start_design()
    sd[5][2] = 0.0  # factor 3 levels are {-1, 1}
    with pytest.raises(ValidationError, match="is not a level"):
        validate_payload(_baseline_payload() | {"start_design": sd})


def test_start_design_wp_level_must_be_constant_within_whole_plot():
    sd = _start_design()
    sd[1][0] = -sd[1][0]  # change the WP level of one run in whole plot 1
    with pytest.raises(ValidationError, match="constant within"):
        validate_payload(_baseline_payload() | {"start_design": sd})


# --- Prior integration rule -------------------------------------

def test_quadrature_defaults_to_axial():
    p = validate_payload(_baseline_payload())
    assert p["quadrature"] == "axial"
    assert p["quad_nodes"] == 2 * p["p_dim"]


def test_gjs_quadrature_node_count():
    payload = _baseline_payload()
    payload["quadrature"] = "GJS"
    p = validate_payload(payload)
    assert p["quadrature"] == "gjs"
    assert p["gjs_radii"] == 2 and p["gjs_rotations"] == 1
    # p = 9: 1 + 2 * (p+1)(p+2) = 221
    assert p["quad_nodes"] == 221


def test_unknown_quadrature_rejected():
    payload = _baseline_payload()
    payload["quadrature"] = "sparse"
    with pytest.raises(ValidationError):
        validate_payload(payload)


def test_gjs_radii_bounds():
    payload = _baseline_payload()
    payload["quadrature"] = "gjs"
    payload["gjs_radii"] = 10
    with pytest.raises(ValidationError):
        validate_payload(payload)


# --- Population-averaged prior mapping -------------------------------------

def test_pa_mapping_default_on_for_pcl():
    import math
    p = validate_payload(_baseline_payload())
    c = (1 + 0.346 * 2.5) ** -0.5
    assert p["pa_mapping"] is True
    assert p["pa_constant"] == pytest.approx(c)
    assert abs(c - 0.732) < 1e-3
    # Given prior is kept; the evaluation prior is mapped.
    assert all(v == 0.0 for v in p["prior_mean"])
    assert p["prior_mean_eval"][1] == pytest.approx(math.log(c))
    assert p["prior_cov_eval"][0][0] == pytest.approx(0.25 * c * c)


def test_pa_mapping_scales_mean_and_full_covariance():
    pl = _baseline_payload()
    pl["sigma2_fixed"] = 1.0
    pl["prior_mean"] = [0.5, 0.1, -0.2, 1.0, -1.0, 0.5, 0.0, 0.3, -0.3]
    pl["prior_cov"] = [[0.25 if i == j else 0.05 for j in range(9)] for i in range(9)]
    p = validate_payload(pl)
    c = (1 + 0.346) ** -0.5
    D = [c, 1, 1] + [c] * 6
    import math
    d = [0, math.log(c), math.log(c)] + [0] * 6
    for i in range(9):
        assert p["prior_mean_eval"][i] == pytest.approx(D[i] * pl["prior_mean"][i] + d[i])
        for j in range(9):
            assert p["prior_cov_eval"][i][j] == pytest.approx(D[i] * pl["prior_cov"][i][j] * D[j])


def test_pa_mapping_not_applied_to_exact_glmm_or_lmm():
    for meth in ("glmm_exact", "lmm"):
        p = validate_payload(dict(_baseline_payload(), eval_method=meth))
        assert p["pa_mapping"] is False and p["pa_constant"] is None
        assert p["prior_mean_eval"] == p["prior_mean"]
        assert p["prior_cov_eval"] == p["prior_cov"]


def test_pa_mapping_applies_to_indep_glm_and_can_be_turned_off():
    p = validate_payload(dict(_baseline_payload(), eval_method="indep_glm"))
    assert p["pa_mapping"] is True
    p = validate_payload(dict(_baseline_payload(), pa_mapping=False))
    assert p["pa_mapping"] is False
    assert p["prior_scale"] == "population_averaged"  # legacy meaning
    assert p["prior_cov_eval"] == p["prior_cov"]


# --- Prior scale (conditional or population-averaged) -----------------------

def _general_prior(pl):
    pl["sigma2_fixed"] = 1.0
    pl["prior_mean"] = [0.5, 0.1, -0.2, 1.0, -1.0, 0.5, 0.0, 0.3, -0.3]
    pl["prior_cov"] = [[0.25 if i == j else 0.05 for j in range(9)] for i in range(9)]
    return pl


def test_prior_scale_default_is_conditional():
    p = validate_payload(_baseline_payload())
    assert p["prior_scale"] == "conditional"
    assert p["prior_mapping"] == "to_population_averaged"


def test_population_averaged_prior_mapped_to_conditional_for_exact_glmm():
    import math
    pl = _general_prior(_baseline_payload())
    pl |= {"eval_method": "glmm_exact", "prior_scale": "population_averaged"}
    p = validate_payload(pl)
    c = (1 + 0.346) ** -0.5
    D = [c, 1, 1] + [c] * 6
    d = [0, math.log(c), math.log(c)] + [0] * 6
    assert p["prior_mapping"] == "to_conditional" and p["pa_mapping"] is False
    assert p["pa_constant"] == pytest.approx(c)
    for i in range(9):
        assert p["prior_mean_eval"][i] == pytest.approx((pl["prior_mean"][i] - d[i]) / D[i])
        for j in range(9):
            assert p["prior_cov_eval"][i][j] == pytest.approx(pl["prior_cov"][i][j] / (D[i] * D[j]))


def test_conditional_to_pa_and_back_is_identity():
    from pcl_designer.validation import map_prior_to_pa, map_prior_to_conditional
    pl = _general_prior(_baseline_payload())
    m1, S1, _ = map_prior_to_pa(pl["prior_mean"], pl["prior_cov"], 4, 2.5)
    m2, S2, _ = map_prior_to_conditional(m1, S1, 4, 2.5)
    assert m2 == pytest.approx(pl["prior_mean"])
    for i in range(9):
        assert S2[i] == pytest.approx(pl["prior_cov"][i])


def test_no_mapping_when_prior_and_criterion_share_a_scale():
    cases = [("glmm_exact", "conditional"), ("copula_pcl", "population_averaged"),
             ("indep_glm", "population_averaged"), ("lmm", "conditional"),
             ("lmm", "population_averaged")]
    for meth, scale in cases:
        p = validate_payload(dict(_baseline_payload(), eval_method=meth, prior_scale=scale))
        assert p["prior_mapping"] == "none" and p["pa_constant"] is None, (meth, scale)
        assert p["prior_mean_eval"] == p["prior_mean"]


def test_prior_scale_overrides_legacy_pa_mapping_and_rejects_bad_value():
    p = validate_payload(dict(_baseline_payload(), pa_mapping=False, prior_scale="conditional"))
    assert p["prior_mapping"] == "to_population_averaged"
    with pytest.raises(ValidationError, match="prior_scale"):
        validate_payload(dict(_baseline_payload(), prior_scale="marginal"))


def test_lmm_ignores_any_prior_sent():
    """The LMM uses no prior: a prior of the wrong size must not block the request."""
    p = validate_payload(dict(_baseline_payload(), eval_method="lmm",
                              prior_mean=[1.0, 2.0], prior_cov=[[1.0]]))
    assert p["prior_mapping"] == "none"
    assert p["prior_mean"] == [0.0] * p["p_dim"]



# --- Completely randomized designs (independent responses) -----------------

def _crd_payload(**kw):
    p = {"structure": "completely_randomized", "N": 13, "K": 3,
         "sp_levels": [[-1, 0, 1], [-1, 0, 1]],
         "model_terms": [[1], [2], [1, 2], [1, 1], [2, 2]], "seed": 5}
    p.update(kw)
    return p


def test_crd_defaults_to_ordinal_glm_with_internal_blocks_and_no_swaps():
    p = validate_payload(_crd_payload())
    assert p["structure"] == "completely_randomized" and p["N"] == 13
    assert p["eval_method"] == "indep_glm"
    assert p["n_sizes"] == [6, 7] and p["num_wp_factors"] == 0
    assert p["swap_moves"] is False
    assert p["term_labels"] == ["X1", "X2", "X1·X2", "X1²", "X2²"]


def test_crd_never_maps_the_prior():
    for scale in ("conditional", "population_averaged"):
        p = validate_payload(_crd_payload(prior_scale=scale, sigma2_fixed=10.0,
                                          prior_mean=[-0.5, 0.0, 1.0, -1.0, 0.5, 0.5, -0.5]))
        assert p["prior_mapping"] == "none" and p["pa_constant"] is None
        assert p["prior_mean_eval"] == p["prior_mean"]
        assert p["prior_scale"] == "as_given"


def test_crd_linear_model_uses_gamma_zero():
    p = validate_payload(_crd_payload(eval_method="lmm", lmm_gamma=1.5))
    assert p["lmm_gamma"] == 0.0


def test_crd_rejects_whole_plot_methods_and_factors():
    for meth in ("copula_pcl", "glmm_exact"):
        with pytest.raises(ValidationError, match="need the split-plot structure"):
            validate_payload(_crd_payload(eval_method=meth))
    with pytest.raises(ValidationError, match="no whole-plot factors"):
        validate_payload(_crd_payload(wp_levels=[[-1, 1]]))
    with pytest.raises(ValidationError, match="N"):
        validate_payload(_crd_payload(N=3))


def test_crd_run_order_is_a_seeded_permutation():
    a = validate_payload(_crd_payload())["run_order"]
    b = validate_payload(_crd_payload())["run_order"]
    c = validate_payload(_crd_payload(seed=6))["run_order"]
    assert a == b and sorted(a) == list(range(1, 14)) and a != c


def test_crd_accepts_levels_key():
    pl = _crd_payload()
    pl["levels"] = pl.pop("sp_levels")
    assert validate_payload(pl)["num_sp_factors"] == 2


def test_split_plot_requests_unchanged_by_structure_key():
    a = validate_payload(_baseline_payload() | {"seed": 3})
    b = validate_payload(_baseline_payload() | {"seed": 3, "structure": "split_plot"})
    assert a == b
    assert a["structure"] == "split_plot" and a["run_order"] is None and a["N"] == 40
    with pytest.raises(ValidationError, match="structure"):
        validate_payload(_baseline_payload() | {"structure": "blocked"})



def test_too_few_runs_for_the_model_rejected():
    terms = [[1], [2], [3], [1, 2], [1, 3], [2, 3], [1, 1], [2, 2], [3, 3]]
    lv = [[-1, 0, 1]] * 3
    with pytest.raises(ValidationError, match="at least 10 runs"):
        validate_payload({"structure": "completely_randomized", "N": 9, "K": 3,
                          "sp_levels": lv, "model_terms": terms})
    p = validate_payload({"structure": "completely_randomized", "N": 10, "K": 3,
                          "sp_levels": lv, "model_terms": terms})
    assert p["N"] == 10
    with pytest.raises(ValidationError, match="at least 7 runs"):
        validate_payload(_baseline_payload() | {"m": 2, "n": 3})
