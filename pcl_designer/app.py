"""Flask application: serves the form and the /api/optimize endpoint."""

from __future__ import annotations

from flask import Flask, jsonify, render_template, request

from . import __version__
from .runner import run_optimization
from .validation import ValidationError, validate_payload


def create_app() -> Flask:
    app = Flask(__name__)

    @app.get("/")
    def index():
        return render_template("index.html", version=__version__)

    @app.get("/api/health")
    def health():
        return jsonify({"ok": True, "version": __version__})

    @app.post("/api/optimize")
    def optimize():
        try:
            params = validate_payload(request.get_json(silent=True))
        except ValidationError as e:
            return jsonify({"ok": False, "error": str(e)}), 400

        try:
            result = run_optimization(params, timeout_sec=params["timeout_sec"])
        except RuntimeError as e:
            return jsonify({"ok": False, "error": str(e)}), 500

        return jsonify({
            "ok": True,
            "result": result,
            "echo": {
                "structure": params["structure"],
                "N": params["N"],
                "run_order": params["run_order"],
                "m": params["m"],
                "K": params["K"],
                "n_sizes": params["n_sizes"],
                "num_factors": params["num_factors"],
                "num_wp_factors": params["num_wp_factors"],
                "num_sp_factors": params["num_sp_factors"],
                "term_labels": params["term_labels"],
                "main_effect_term_indices": params["main_effect_term_indices"],
                "p_dim": params["p_dim"],
                "eval_method": params["eval_method"],
                "sigma2_fixed": params["sigma2_fixed"],
                "lambda_fixed": params["lambda_fixed"],
                "copula_type": params["copula_type"],
                "copula_family": params["copula_family"],
                "seed": params["seed"],
                "num_starts": params["num_starts"],
                "quadrature": params["quadrature"],
                "quad_nodes": params["quad_nodes"],
                "swap_moves": params["swap_moves"],
                "prior_scale": params["prior_scale"],
                "prior_mapping": params["prior_mapping"],
                "pa_mapping": params["pa_mapping"],
                "pa_constant": params["pa_constant"],
                "lmm_gamma": params["lmm_gamma"],
                "warm_start": params["start_design"] is not None or params["warm_start"] == "lmm",
                "warm_start_kind": "lmm" if params["warm_start"] == "lmm"
                else ("design" if params["start_design"] is not None else None),
            },
        })

    return app


app = create_app()
