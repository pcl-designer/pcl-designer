"""Tests for lmm_start.py — the linear-mixed-model warm start."""

import math

import pytest

from pcl_designer.lmm_start import (
    _block_info,
    _logdet,
    default_gamma,
    lmm_criterion,
    lmm_design,
)
from pcl_designer.validation import ValidationError, validate_payload


def _baseline_payload():
    return {
        "m": 10,
        "n": 4,
        "K": 4,
        "wp_levels": [[-1, 1]],
        "sp_levels": [[-1, 1], [-1, 1]],
        "model_terms": [[1], [2], [3], [1, 2], [1, 3], [2, 3]],
        "seed": 8675309,
    }


def test_default_gamma_is_latent_ratio():
    assert default_gamma(2.5) == pytest.approx(2.5 / (math.pi ** 2 / 3))


def test_logdet_matches_closed_form():
    A = [[4.0, 2.0], [2.0, 3.0]]
    assert _logdet(A) == pytest.approx(math.log(8.0))
    assert _logdet([[1.0, 2.0], [2.0, 1.0]]) == -math.inf


def test_block_info_matches_direct_inverse():
    # V = I + g J for n = 2 has inverse (I - a J), a = g / (1 + 2 g).
    rows = [[1.0, -1.0], [1.0, 1.0]]
    g = 0.5
    B = _block_info(rows, g)
    a = g / (1 + 2 * g)
    Vinv = [[1 - a, -a], [-a, 1 - a]]
    direct = [[sum(rows[r][i] * Vinv[r][s] * rows[s][j] for r in range(2) for s in range(2))
               for j in range(2)] for i in range(2)]
    for i in range(2):
        for j in range(2):
            assert B[i][j] == pytest.approx(direct[i][j])


def test_lmm_design_shape_levels_and_whole_plots():
    p = validate_payload(_baseline_payload())
    r = lmm_design(p["n_sizes"], p["wp_levels"], p["sp_levels"], p["model_terms"],
                   default_gamma(2.5), num_starts=5, seed=1)
    X = r["design"]
    assert len(X) == 40 and all(len(row) == 3 for row in X)
    assert all(v in (-1.0, 1.0) for row in X for v in row)
    for b in range(10):
        assert len({X[4 * b + k][0] for k in range(4)}) == 1   # WP factor constant in a whole plot
    assert r["criterion"] == pytest.approx(
        lmm_criterion(X, p["n_sizes"], p["model_terms"], default_gamma(2.5)))


def test_lmm_design_is_reproducible_for_a_seed():
    p = validate_payload(_baseline_payload())
    args = (p["n_sizes"], p["wp_levels"], p["sp_levels"], p["model_terms"], 0.76)
    assert lmm_design(*args, num_starts=3, seed=7)["design"] == lmm_design(*args, num_starts=3, seed=7)["design"]


def test_lmm_design_beats_its_random_starts():
    p = validate_payload(_baseline_payload())
    args = (p["n_sizes"], p["wp_levels"], p["sp_levels"], p["model_terms"], 0.76)
    best = lmm_design(*args, num_starts=10, seed=3)["criterion"]
    one = lmm_design(*args, num_starts=1, seed=3)["criterion"]
    assert best >= one - 1e-12


def test_validation_warm_start_lmm_defaults():
    p = validate_payload(_baseline_payload() | {"warm_start": "lmm", "sigma2_fixed": 2.5})
    assert p["warm_start"] == "lmm"
    assert p["lmm_gamma"] == pytest.approx(default_gamma(2.5))
    assert p["lmm_starts"] == 100


def test_validation_warm_start_defaults_to_none():
    p = validate_payload(_baseline_payload())
    assert p["warm_start"] is None


def test_validation_rejects_both_warm_starts():
    start = [[-1.0, -1.0, -1.0]] * 40
    with pytest.raises(ValidationError):
        validate_payload(_baseline_payload() | {"warm_start": "lmm", "start_design": start})


def test_validation_rejects_unknown_warm_start():
    with pytest.raises(ValidationError):
        validate_payload(_baseline_payload() | {"warm_start": "random"})


# --- v1.1.0: LMM as a design method, whole-plot swaps, swap_moves option ---

def test_swaps_never_worse_than_coordinate_exchange_alone():
    p = validate_payload(_baseline_payload() | {"wp_levels": [[-1, 0, 1]],
                                                  "sp_levels": [[-1, 0, 1], [-1, 0, 1]]})
    args = (p["n_sizes"], p["wp_levels"], p["sp_levels"], p["model_terms"], 0.76)
    for seed in (1, 2, 3):
        ce = lmm_design(*args, num_starts=1, seed=seed, swaps=False)["criterion"]
        sw = lmm_design(*args, num_starts=1, seed=seed, swaps=True)["criterion"]
        assert sw >= ce - 1e-9


def test_lmm_design_uneven_whole_plot_sizes():
    p = validate_payload(_baseline_payload() | {"m": 3, "n": [2, 3, 4]})
    r = lmm_design(p["n_sizes"], p["wp_levels"], p["sp_levels"], p["model_terms"],
                   0.76, num_starts=3, seed=5)
    X = r["design"]
    assert len(X) == 9
    for start, size in ((0, 2), (2, 3), (5, 4)):
        assert len({X[start + k][0] for k in range(size)}) == 1
    assert r["criterion"] == pytest.approx(
        lmm_criterion(X, p["n_sizes"], p["model_terms"], 0.76))


def test_model_matrix_matches_terms():
    from pcl_designer.lmm_start import model_matrix
    M = model_matrix([[1.0, -1.0, 1.0]], [[1], [2], [3], [1, 2], [2, 3]])
    assert M == [[1.0, -1.0, 1.0, -1.0, -1.0]]


def test_validation_lmm_method_and_swap_default():
    p = validate_payload(_baseline_payload() | {"eval_method": "lmm"})
    assert p["eval_method"] == "lmm" and p["swap_moves"] is True
    p = validate_payload(_baseline_payload() | {"swap_moves": False})
    assert p["swap_moves"] is False


def test_validation_rejects_lmm_warm_start_with_lmm_method():
    with pytest.raises(ValidationError, match="warm_start"):
        validate_payload(_baseline_payload() | {"eval_method": "lmm", "warm_start": "lmm"})


def test_validation_methods_whitelist():
    for m in ("copula_pcl", "glmm_exact", "lmm", "indep_glm"):
        assert validate_payload(_baseline_payload() | {"eval_method": m})["eval_method"] == m
    with pytest.raises(ValidationError, match="eval_method must be"):
        validate_payload(_baseline_payload() | {"eval_method": "glmm_approx"})


def test_run_optimization_lmm_needs_no_binary():
    from pcl_designer.runner import run_optimization
    p = validate_payload(_baseline_payload() | {"eval_method": "lmm", "lmm_starts": 5})
    r = run_optimization(p)
    assert r["n_rows"] == 40 and r["n_cols"] == 6 and r["binary_path"] is None
    assert math.isfinite(r["d_criterion"])
