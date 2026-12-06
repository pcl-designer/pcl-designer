# PCL Designer

Browser-based desktop application for generating optimal D-designs for
ordinal split-plot experiments using the pairwise composite likelihood (PCL)
surrogate from the accompanying methods manuscript (under review).

- **No MATLAB required.** Wraps the production CE binary in a local web UI.
- **Nothing leaves your machine.** All computation is local; no network calls.
- **Cross-platform.** Single-file executable for macOS (arm64, Intel), Linux, Windows.

---

## For practitioners (download and use)

1. Download the installer for your platform from
   [Releases](../../releases/latest):
   - macOS Apple Silicon (M1/M2/M3/M4): `PCLDesigner-macos-arm64`
   - Linux x86_64: `PCLDesigner-linux-x86_64`
   - Windows x86_64: `PCLDesigner-windows-x86_64.exe`

   *Intel Mac builds are not included by default* (the GitHub-hosted
   Intel runners are unreliable). If you need one, clone this repo on an
   Intel Mac and run `bash scripts/build_binary.sh` to produce a binary
   locally.
2. Double-click to launch. A console window opens, and your default browser
   opens to a form at `http://localhost:8765`.
3. Fill in the design parameters (block size, factors, model terms, etc.) and
   click **Generate optimal design**.
4. The design matrix appears in the browser. Download as CSV or JSON.
5. Close the console window to quit the app.

### Unsigned-binary warnings

PCL Designer is currently unsigned. On first launch you'll see:

- **macOS:** "App can't be opened because Apple cannot check it for malicious
  software." Right-click the app → **Open** → confirm in the dialog. Only
  needed the first time.
- **Windows:** "Windows protected your PC." Click **More info** → **Run anyway.**
- **Linux:** No prompt; you may need to `chmod +x PCLDesigner-linux-x86_64`.

---

## For developers

### Run from source

```bash
# (Clone or unzip the supplied source archive)
cd pcl-designer

# Place the per-platform production_ce binary in binaries/
# (e.g., build it from the methods paper's reproducibility archive)

python -m venv .venv
source .venv/bin/activate   # macOS / Linux
# .venv\Scripts\activate    # Windows
pip install -e ".[dev]"
python -m pcl_designer
```

The browser will open to `http://localhost:8765` automatically.

### Run the tests

```bash
pytest
```

Tests cover input validation, CSV writing, output parsing, and Flask routes.
They do not invoke the C binary itself.

### Package a standalone executable

```bash
pyinstaller packaging/pcl_designer.spec
# Output appears at dist/PCLDesigner (or PCLDesigner.exe on Windows)
```

The PyInstaller spec auto-picks the correct `production_ce` binary from
`binaries/` based on the build host. Build on the OS you want to target;
or push a tag (`git tag v0.1.0 && git push --tags`) to trigger the
GitHub Actions matrix build for all four platforms.

### Repo layout

```
pcl-designer/
├── pyproject.toml
├── pcl_designer/
│   ├── __init__.py
│   ├── __main__.py            ← launcher: starts Waitress, opens browser
│   ├── app.py                 ← Flask routes
│   ├── runner.py              ← writes CSVs, spawns binary, parses output
│   ├── validation.py          ← input validation with friendly errors
│   ├── templates/index.html
│   └── static/{style.css,app.js}
├── csrc/production_ce/        ← vendored C source for production_ce
├── scripts/build_binary.sh    ← builds C source + bundles runtime libs
├── binaries/                  ← populated by build_binary.sh (gitignored)
├── packaging/pcl_designer.spec
├── tests/{test_validation,test_runner,test_app,test_lmm_start}.py
└── .github/workflows/release.yml
```

### What the binary expects

`runner.py` mirrors `call_gap_primary_standalone.m` from the methods
paper's reproducibility archive. It writes seven artifacts into a temporary directory, plus an optional eighth:

| File | Shape | Notes |
|---|---|---|
| `priorMean.csv` | 1 × p | Defaults to zeros |
| `priorCov.csv` | p × p | Defaults to 0.25 · I |
| `wp_levels.csv` | #WP × max_levels | NaN-padded |
| `sp_levels.csv` | #SP × max_levels | NaN-padded |
| `modelTerms.csv` | #terms × max_term_len | Zero-padded; a repeated index is a power (`1,1` = x₁²) |
| `n_sizes.csv` | 1 × m | Block sizes per whole plot |
| `config.txt` | Key=value | `m`, `K`, `seed`, `copula_type` (0 = Frank, 1 = Clayton), `sigma2_fixed`, `lambda_fixed`, `evalMethod`, `crit_mode`, `num_starts`, `quadrature` (`axial` default, or `gjs`), `gjs_radii` (default 2), `gjs_rotations` (default 1), `write_restarts` (0 default; 1 writes `restart_design_NN.csv` and `restart_diagnostics.csv`), `swap_moves` (1 default from the app, 0 = coordinate exchange only; the binary itself defaults to 0) |
| `start_design.csv` (optional) | N × #factors | Warm start: factor levels of every run, whole-plot factors first, rows grouped by whole plot. When present it replaces the random starting design of restart 1. |

Then spawns `production_ce` with the tempdir as cwd, parses
`OptimalDesign_Output.csv` and the `D-Criterion:` line from stdout.

### Design methods

`eval_method` selects the design criterion.

| `eval_method` | Method | Use it when |
|---|---|---|
| `lmm` | D-optimal split-plot design for a normal linear mixed model, Var(**y**_i) ∝ **I** + γ**J**, with an intercept | The prior on the coefficients is centered at zero. The design needs no prior and takes seconds. It runs in Python (`lmm_start.py`), not in the binary. |
| `glmm_exact` | Pseudo-Bayesian D-optimal design under the exact cumulative-logit GLMM | Effects are expected away from zero and the K^n outcomes of a whole plot are affordable. It is the reference. |
| `copula_pcl` (default) | The same criterion with the pairwise composite likelihood (PCL) copula surrogate | Effects are expected away from zero and the exact GLMM is too slow (larger blocks, more categories, more restarts). |
| `indep_glm` | Cumulative-logit model that ignores the whole-plot correlation | Comparison only. |

For `lmm` the reported criterion is log det Σ_i **X**_i′**V**⁻¹**X**_i, not an ordinal D-criterion, and γ defaults to σ²/(π²/3) (set it with `lmm_gamma`; `lmm_starts` restarts, default 100).

### Completely randomized designs (independent responses)

`structure = "completely_randomized"` designs N independent runs. The request gives `N` (at least 4), `K`, the factors in `sp_levels` (or `levels`, with `wp_levels` empty), `model_terms`, and optionally the prior, `crit_mode`, `num_starts`, `quadrature` and `seed`. `eval_method` is `indep_glm` (the ordinal GLM, the default) or `lmm` (the D-optimal design for a normal response, with γ = 0, so its criterion is log det **X**′**X**). `copula_pcl` and `glmm_exact` are rejected, because they model whole-plot correlation. The app passes the request to the binary as two internal blocks of ⌊N/2⌋ and ⌈N/2⌉ runs with swap moves off and the prior used as given (there is no random effect, so no mapping). The block split does not affect either criterion, which sums over independent runs. The response echoes `structure`, `N` and `run_order`, a random permutation of 1..N fixed by the seed giving the position at which each run is carried out. Factor labels are `X1`, `X2`, .... Without `structure`, or with `structure = "split_plot"`, requests behave as before.

### Prior scale (population-averaged mapping)

The prior is a prior in gap coordinates (alpha_1, log Delta_1, ..., beta_1, ...) on one of two scales, set by
`prior_scale`. The exact GLMM has conditional coefficients. The PCL surrogate and the independence GLM model each
response's marginal distribution, so their coefficients are population-averaged, smaller than the conditional
ones by about c = (1 + 0.346 sigma^2)^(-1/2) (Zeger, Liang and Albert, 1988, *Biometrics* 44:1049-1060). Either
scale is a valid way to state prior knowledge. The app maps the prior before writing `priorMean.csv` and
`priorCov.csv` only when the prior and the criterion are on different scales:

- `prior_scale = "conditional"` (the default) with `copula_pcl` or `indep_glm`: theta_PA = D theta + d with
  D = diag(c, 1_{K-2}, c 1_q) and d = (0, log(c) 1_{K-2}, 0_q), so N(mu, Sigma) becomes N(D mu + d, D Sigma D).
  This multiplies alpha_1 and every beta by c and adds log c to every log-gap, so that T(D theta + d) = c T(theta).
- `prior_scale = "population_averaged"` with `glmm_exact`: the inverse, N(D^-1 (mu - d), D^-1 Sigma D^-1).
- Otherwise the prior is used as given. The linear mixed model uses no prior.

The mapping uses the whole-plot variance `sigma2_fixed` (c = 0.732 at the default 2.5) and costs nothing at
search time. The response echoes `prior_scale`, `prior_mapping` (`none`, `to_population_averaged` or
`to_conditional`) and `pa_constant`. For backward compatibility a request without `prior_scale` may still send
`pa_mapping = false` with a marginal method, which means the prior is already population-averaged.

### Search moves

With `swap_moves` true (the default), each coordinate-exchange pass is followed by a pass that swaps the
sub-plot settings of two runs in different whole plots and a pass that swaps the settings of two whole
plots, repeated until no move improves the criterion. Coordinate exchange alone cannot make these moves
without passing through a worse design. Swaps cost more per restart but find better designs at high
parameter dimension; in the accompanying paper's case study (p = 18), 15 restarts with swaps found better
designs than 100 restarts without them in less than half the time. Set `swap_moves` to false for
coordinate exchange alone, as in v1.0.0. The `lmm` method uses the same moves.

### Linear-mixed-model warm start

With `warm_start = "lmm"` in the request (or *Warm start: linear-mixed-model design* in the web form),
`lmm_start.py` first builds the D-optimal split-plot design for a normal response with a shared
whole-plot random effect, Var(**y**_i) ∝ **I** + γ**J**, and an intercept, by coordinate exchange over
the same candidate level combinations (`lmm_starts` restarts, default 100, same seed). The variance
ratio γ defaults to σ²/(π²/3), the whole-plot-to-residual ratio on the latent logistic scale, and can be
set with `lmm_gamma`. The design is passed to the binary as `start_design.csv`, so it replaces the random
starting design of restart 1. The LMM information does not depend on the regression coefficients, so
this step needs no prior and takes seconds. When the coefficient prior is centered at zero the LMM design
is close to optimal for the ordinal criterion; otherwise it is a strong starting design for the ordinal
search.

### Building the binaries

The C source for `production_ce` lives in `csrc/production_ce/` (vendored
from the methods paper's reproducibility scaffold). To build for your current
host and stage the result in `binaries/`:

```bash
bash scripts/build_binary.sh
```

This does three things:

1. Runs `make` in `csrc/production_ce/`.
2. Copies the resulting executable into `binaries/` with the
   platform-suffixed name PyInstaller expects
   (`production_ce_macos_arm64`, `production_ce_linux_x86_64`,
   `production_ce_windows_x86_64.exe`, etc.).
3. **Bundles the dynamic runtime dependencies alongside the binary** and
   rewrites the binary's dynamic-loader paths so it loads them from its
   own directory rather than the build host's absolute paths:

| Platform | Runtime libs bundled | Loader fix |
|---|---|---|
| macOS | `libomp.dylib` | `install_name_tool -change @executable_path/...` |
| Linux | `libgomp.so.1` | `patchelf --set-rpath '$ORIGIN'` |
| Windows (MINGW64) | `libgomp-1.dll`, `libgcc_s_seh-1.dll`, `libwinpthread-1.dll` | (Windows loads DLLs from the .exe's directory by default) |

After `build_binary.sh` runs, the contents of `binaries/` are portable to
any same-OS / same-arch machine — no Homebrew, no MSYS2, no apt-installed
gcc required on the user's side. The PyInstaller spec picks up the
binary *and* its bundled runtime libs and packages them all into the
final standalone executable.

The CI workflow (`.github/workflows/release.yml`) runs `build_binary.sh`
on each platform automatically; you only need to invoke it manually when
testing locally before pushing a release tag.

---

## Citing

If PCL Designer is part of work you publish, please cite the underlying
methods paper:

> [Author(s) anonymized for peer review] (under review). *Robust
> D-Optimal Designs for Ordinal Split-Plot Experiments via a
> Pairwise Composite Likelihood Surrogate.*

## License

MIT — see `LICENSE`.

## Changelog

- **v1.1.0** --- Design methods, search moves and prior mapping. The version cited in the accompanying paper.
  - Swap moves (`swap_moves`, on by default): sub-plot swaps between whole plots and whole-plot swaps after each coordinate-exchange pass, in the binary and in the LMM search. With `swap_moves=0` the binary reproduces v1.0.0 exactly.
  - New `eval_method = "lmm"`: the D-optimal split-plot design for a normal linear mixed model, computed in Python without a prior (`pcl_designer/lmm_start.py`).
  - Linear-mixed-model warm start for the ordinal methods (`warm_start = "lmm"`, `lmm_gamma`, `lmm_starts`).
  - The independence GLM is offered as `eval_method = "indep_glm"`. `glmm_approx`, a conditional-GLMM approximation that the web form had mislabeled as the independence GLM, is no longer accepted.
  - The web form has a *Method* section with guidance on choosing among the four methods.
  - Prior scale (`prior_scale`, `conditional` by default or `population_averaged`): the prior is mapped only when it and the criterion are on different scales, to the population-averaged scale of `copula_pcl` and `indep_glm`, N(D mu + d, D Sigma D) with c = (1 + 0.346 sigma^2)^(-1/2), or back to the conditional scale of `glmm_exact`. The web form shows sigma^2 for every method and a *Prior is stated on* choice for every method that uses a prior; with `lmm` it hides the prior inputs, prior integration, criterion mode, restart count and timeout, and the server ignores any prior sent; the result panel reports the mapping and c. `pa_mapping = false` is still accepted with its old meaning.
  - Completely randomized designs for independent ordinal responses (`structure = "completely_randomized"`, `N`): the ordinal GLM (`indep_glm`) or the linear model (`lmm` with γ = 0), no σ², no prior mapping and no swap moves, and a seeded randomized run order. The web form has a *Structure* choice. `lmm_gamma = 0` is now accepted.
  - Requests with fewer runs than model terms plus one are rejected. The engine's ridge used to return a finite but meaningless criterion for them.
  - The web form lists the method right after the design structure and shows only the inputs the chosen method uses. The results page no longer shows the binary's raw output, which stays in the JSON download (`raw_stdout`).
  - Quadratic model terms in the web form: a *Full quadratic* quick-fill button, the hint `1 1` = quadratic term, result labels such as `WP1²`, and a validation error when a term's power is not below the factor's number of distinct levels (e.g. a squared two-level factor). The binary already accepted repeated indices in `modelTerms.csv`.
  - The binary's log line now reads "Search moves: coordinate exchange + sub-plot and whole-plot swaps". The search itself is unchanged.
- **v1.0.0** --- First public release.
  - Coordinate-exchange search for split-plot designs with an ordinal response under the PCL copula surrogate (`copula_pcl`; Frank or Clayton copula) or the exact GLMM (`glmm_exact`), with the exact copula and the independence GLM available for diagnostics.
  - Fisher scores by central finite differences in the effective coordinates (the sub-plot linear predictors and the cutpoints), mapped to the full parameter vector by the chain rule: min(*p*, *n*+*K*-1) coordinates for the exact GLMM and min(*p*, *K*+1) for the PCL surrogate.
  - PCL block weighting 1/(n_i - 1), the standard composite-likelihood weighting for unequal cluster sizes (Varin, Reid & Firth, 2011, *Statistica Sinica* 21:5-42). For balanced designs it shifts the reported criterion by the constant *p* ln(*n*-1) and does not change design selection.
  - Prior integration by the 2p-node axial rule (`quadrature=axial`, the default) or by the spherical-radial rule of Gotwalt, Jones and Steinberg (2009, *Technometrics* 51:88-95; `quadrature=gjs`, 1 + 2(p+1)(p+2) nodes), recommended when the prior on the coefficients is wide. Under the latter, a design whose information is singular at any node is rejected, because the simplex vertex weights are negative for p > 7.
  - Configurable restart count (`num_starts`, default 15, maximum 1024); for a given seed the first 15 restarts of a larger run reproduce a default run. `write_restarts=1` saves each restart's final design and criterion.
  - Optional warm start (`start_design.csv`), and in the web interface refinement of a PCL design by one exact-GLMM restart started from it.
  - Web interface with custom priors in the gap coordinates, copula-family selection, and conversion of a GLMM whole-plot variance to the copula parameter by the Kendall's-tau calibration of the paper (also `python -m pcl_designer.dependence`).
