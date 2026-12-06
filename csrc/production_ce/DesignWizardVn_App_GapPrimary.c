/*
 * Prerelease License - for engineering feedback and testing purposes
 * only. Not for sale.
 * File: DesignWizardVn_App_GapPrimary.c
 *
 * MATLAB Coder version            : 24.1
 * C/C++ source code generated on  : 23-Nov-2026 17:13:35
 */

/* Include Files */
#include "DesignWizardVn_App_GapPrimary.h"
#include "DesignWizardVn_App_GapPrimary_data.h"
#include "DesignWizardVn_App_GapPrimary_emxutil.h"
#include "DesignWizardVn_App_GapPrimary_initialize.h"
#include "DesignWizardVn_App_GapPrimary_rtwutil.h"
#include "DesignWizardVn_App_GapPrimary_types.h"
#include "blockedSummation.h"
#include "eml_mtimes_helper.h"
#include "gjs_full_rule.h"
#include "minOrMax.h"
#include "mldivide.h"
#include "mod.h"
#include "mtimes.h"
#include "rand.h"
#include "repmat.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "var.h"
#include "xpotrf.h"
#include "omp.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Variable Definitions */
static const char cv[128] = {
    '\x00', '\x01', '\x02', '\x03', '\x04', '\x05', '\x06', '\a',   '\b',
    '\t',   '\n',   '\v',   '\f',   '\r',   '\x0e', '\x0f', '\x10', '\x11',
    '\x12', '\x13', '\x14', '\x15', '\x16', '\x17', '\x18', '\x19', '\x1a',
    '\x1b', '\x1c', '\x1d', '\x1e', '\x1f', ' ',    '!',    '\"',   '#',
    '$',    '%',    '&',    '\'',   '(',    ')',    '*',    '+',    ',',
    '-',    '.',    '/',    '0',    '1',    '2',    '3',    '4',    '5',
    '6',    '7',    '8',    '9',    ':',    ';',    '<',    '=',    '>',
    '?',    '@',    'a',    'b',    'c',    'd',    'e',    'f',    'g',
    'h',    'i',    'j',    'k',    'l',    'm',    'n',    'o',    'p',
    'q',    'r',    's',    't',    'u',    'v',    'w',    'x',    'y',
    'z',    '[',    '\\',   ']',    '^',    '_',    '`',    'a',    'b',
    'c',    'd',    'e',    'f',    'g',    'h',    'i',    'j',    'k',
    'l',    'm',    'n',    'o',    'p',    'q',    'r',    's',    't',
    'u',    'v',    'w',    'x',    'y',    'z',    '{',    '|',    '}',
    '~',    '\x7f'};

static const double dv[16] = {
    -4.6887389393058179, -3.8694479048601225,  -3.176999161979956,
    -2.5462021578474809, -1.9517879909162539,  -1.3802585391988806,
    -0.8229514491446559, -0.27348104613815238, 0.27348104613815238,
    0.8229514491446559,  1.3802585391988806,   1.9517879909162539,
    2.5462021578474809,  3.176999161979956,    3.8694479048601225,
    4.6887389393058179};

static const double dv1[16] = {
    1.4978147231618198E-10, 1.3094732162868036E-7, 1.5300032162487357E-5,
    0.00052598492657390838, 0.0072669376011847324, 0.047284752354014067,
    0.15833837275094967,    0.28656852123801213,   0.28656852123801213,
    0.15833837275094967,    0.047284752354014067,  0.0072669376011847324,
    0.00052598492657390838, 1.5300032162487357E-5, 1.3094732162868036E-7,
    1.4978147231618198E-10};

/* Function Declarations */
static double GLMM_ordinal_marginalPMF_eta(const emxArray_real_T *y,
                                           const emxArray_real_T *eta0,
                                           const emxArray_real_T *alpha,
                                           double sigma2, int K);

static void b_computeFisher_Copula(const emxArray_real_T *theta,
                                   const emxArray_real_T *Xwp, int K, double q,
                                   double type,
                                   const double lambda_fixed_data[],
                                   const int lambda_fixed_size[2],
                                   emxArray_real_T *b_I);

static double b_copula_pmf_eta(const emxArray_real_T *y,
                               const emxArray_real_T *xb,
                               const emxArray_real_T *alpha, double lam,
                               double type, int K);

static void binary_expand_op(emxArray_real_T *in1, int in2,
                             const emxArray_real_T *in3);

static void binary_expand_op_10(emxArray_real_T *in1,
                                const emxArray_real_T *in2, int in3,
                                const emxArray_real_T *in4);

static void binary_expand_op_12(emxArray_real_T *in1, double in2,
                                const emxArray_real_T *in3);

static void binary_expand_op_2(double in1_data[], int in1_size[2],
                               const emxArray_real_T *in2, int in3,
                               const emxArray_real_T *in4, double in5, int in6,
                               int in7);

static void binary_expand_op_3(double in1_data[], int in1_size[2],
                               const emxArray_real_T *in2, int in3,
                               const emxArray_real_T *in4, double in5, int in6);

static void binary_expand_op_4(emxArray_real_T *in1, int in2,
                               const emxArray_real_T *in3,
                               const emxArray_real_T *in4);

static void binary_expand_op_5(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const emxArray_real_T *in3);

static void binary_expand_op_6(emxArray_real_T *in1, double in2,
                               const emxArray_real_T *in3);

static void binary_expand_op_8(emxArray_real_T *in1, const emxArray_real_T *in2,
                               double in3, const emxArray_real_T *in4,
                               const emxArray_real_T *in5);

static void binary_expand_op_9(emxArray_real_T *in1, double in2,
                               const emxArray_real_T *in3);

static void
build_model_row(const double wp_lev_data[], const int wp_lev_size[2],
                const double sp_lev_data[], const int sp_lev_size[2],
                const emxArray_cell_wrap_0 *modelTerms, emxArray_real_T *xrow);

static void c_computeFisher_Copula(const emxArray_real_T *theta,
                                   const emxArray_real_T *Xwp, int K, double q,
                                   double type,
                                   const double lambda_fixed_data[],
                                   const int lambda_fixed_size[2],
                                   emxArray_real_T *b_I);

static double calculate_penalty(const emxArray_real_T *idx_wp,
                                const emxArray_real_T *idx_sp_full, double m,
                                const emxArray_real_T *n, double N,
                                const emxArray_real_T *wp_combos,
                                const emxArray_real_T *sp_combos, double w,
                                double s);

static double computeCriterion_otf(
    const double idx_data[], double m, const emxArray_real_T *n, double N,
    const emxArray_real_T *weights, double p, const char crit_mode_data[],
    const int crit_mode_size[2], const emxArray_real_T *wp_combos,
    const emxArray_real_T *sp_combos, const emxArray_real_T *thetaGrid,
    int K_int, double q, const double sigma2_fixed_data[],
    const int sigma2_fixed_size[2], const double lambda_fixed_data[],
    const int lambda_fixed_size[2], double copulaType, bool is_glmm_approx,
    bool is_glmm_exact, bool is_copula_pcl, bool is_copula_pcl_godambe,
    bool is_indep_glm, const emxArray_cell_wrap_0 *modelTerms);

static void computeFisher_Copula(const emxArray_real_T *theta,
                                 const emxArray_real_T *Xwp, int K, double q,
                                 double type, const double lambda_fixed_data[],
                                 const int lambda_fixed_size[2],
                                 emxArray_real_T *b_I);

static void computeFisher_GLMM_Exact(const emxArray_real_T *theta,
                                     const emxArray_real_T *Xwp, int K,
                                     double q, const double sigma2_fixed_data[],
                                     const int sigma2_fixed_size[2],
                                     emxArray_real_T *b_I);

static int coordinate_exchange_otf(
    double m, const emxArray_real_T *n, double N,
    const emxArray_real_T *weights, double p, const char crit_mode_data[],
    const int crit_mode_size[2], double nvars, const emxArray_real_T *lb,
    const emxArray_real_T *ub, const emxArray_real_T *wp_combos,
    const emxArray_real_T *sp_combos, const emxArray_real_T *thetaGrid,
    int K_int, double q, const double sigma2_fixed_data[],
    const int sigma2_fixed_size[2], const double lambda_fixed_data[],
    const int lambda_fixed_size[2], double copulaType, bool is_glmm_approx,
    bool is_glmm_exact, bool is_copula_pcl, bool is_copula_pcl_godambe,
    bool is_indep_glm, const emxArray_cell_wrap_0 *modelTerms,
    double num_starts, bool has_start, const emxArray_real_T *start_idx_vec,
    double swap_moves, double best_idx_data[], emxArray_real_T *best_idxs,
    double best_crits_data[], double *best_crit, int *best_crits_size);

static double copula_pmf_eta(const double y[2], const double xb[2],
                             const emxArray_real_T *alpha, double lam,
                             double type, int K);

static void design_to_idx(const emxArray_real_T *startX, double m,
                          const emxArray_real_T *n, double N,
                          const emxArray_real_T *wp_combos,
                          const emxArray_real_T *sp_combos,
                          emxArray_real_T *idx);

static double evaluate_copula_pmf(const double y[2], const emxArray_real_T *Xwp,
                                  const emxArray_real_T *th, int K, double q,
                                  double type, const double lambda_fixed_data[],
                                  const int lambda_fixed_size[2]);

static double generate_combos(const cell_wrap_0 levelSets_data[],
                              const int levelSets_size[2],
                              emxArray_real_T *combos);

static void plus(emxArray_real_T *in1, const emxArray_real_T *in2);

static void reconstruct_design(const double idx_data[], double m,
                               const emxArray_real_T *n, double N,
                               const emxArray_real_T *wp_combos,
                               const emxArray_real_T *sp_combos,
                               const emxArray_cell_wrap_0 *modelTerms, double q,
                               emxArray_real_T *X);

static double rt_roundd_snf(double u);

static void univariateOrdinalFisher(double linpred,
                                    const emxArray_real_T *alpha, int K,
                                    const emxArray_real_T *xrow,
                                    emxArray_real_T *I1);

/* Function Definitions */
/*
 * Arguments    : const emxArray_real_T *y
 *                const emxArray_real_T *eta0
 *                const emxArray_real_T *alpha
 *                double sigma2
 *                int K
 * Return Type  : double
 */
static double GLMM_ordinal_marginalPMF_eta(const emxArray_real_T *y,
                                           const emxArray_real_T *eta0,
                                           const emxArray_real_T *alpha,
                                           double sigma2, int K)
{
  emxArray_real_T *eta;
  const double *alpha_data;
  const double *eta0_data;
  const double *y_data;
  double pr;
  double *eta_data;
  int b_i;
  int i;
  int kk;
  int loop_ub_tmp;
  alpha_data = alpha->data;
  eta0_data = eta0->data;
  y_data = y->data;
  pr = 0.0;
  loop_ub_tmp = eta0->size[0];
  i = y->size[1];
  emxInit_real_T(&eta, 1);
  for (kk = 0; kk < 16; kk++) {
    double delta;
    double pr_cond;
    delta = sqrt(2.0 * sigma2) * dv[kk];
    b_i = eta->size[0];
    eta->size[0] = loop_ub_tmp;
    emxEnsureCapacity_real_T(eta, b_i);
    eta_data = eta->data;
    for (b_i = 0; b_i < loop_ub_tmp; b_i++) {
      eta_data[b_i] = eta0_data[b_i] + delta;
    }
    pr_cond = 1.0;
    for (b_i = 0; b_i < i; b_i++) {
      double p1;
      delta = y_data[b_i];
      if (delta < 0.0) {
        p1 = 0.0;
      } else if (delta >= (double)K - 1.0) {
        p1 = 1.0;
      } else {
        p1 = 1.0 /
             (exp(-(alpha_data[(int)(delta + 1.0) - 1] + eta_data[b_i])) + 1.0);
      }
      if (delta - 1.0 < 0.0) {
        delta = 0.0;
      } else if (delta - 1.0 >= (double)K - 1.0) {
        delta = 1.0;
      } else {
        delta = 1.0 / (exp(-(alpha_data[(int)((delta - 1.0) + 1.0) - 1] +
                             eta_data[b_i])) +
                       1.0);
      }
      pr_cond *= fmax(p1 - delta, 2.2204460492503131E-16);
    }
    pr += dv1[kk] * pr_cond;
  }
  emxFree_real_T(&eta);
  return fmax(pr, 2.2204460492503131E-16);
}

/*
 * Arguments    : const emxArray_real_T *theta
 *                const emxArray_real_T *Xwp
 *                int K
 *                double q
 *                double type
 *                const double lambda_fixed_data[]
 *                const int lambda_fixed_size[2]
 *                emxArray_real_T *b_I
 * Return Type  : void
 */
static void b_computeFisher_Copula(const emxArray_real_T *theta,
                                   const emxArray_real_T *Xwp, int K, double q,
                                   double type,
                                   const double lambda_fixed_data[],
                                   const int lambda_fixed_size[2],
                                   emxArray_real_T *b_I)
{
  emxArray_real_T *Hess;
  emxArray_real_T *X_pair;
  emxArray_real_T *x_mm;
  emxArray_real_T *x_mp;
  emxArray_real_T *x_pm;
  emxArray_real_T *x_pp;
  emxArray_uint32_T *Y_pairs;
  const double *Xwp_data;
  const double *theta_data;
  double n_outcomes_tmp;
  double *I_data;
  double *X_pair_data;
  double *x_mm_data;
  double *x_mp_data;
  double *x_pm_data;
  double *x_pp_data;
  int b_i;
  int b_y1;
  int i;
  int i1;
  int i2;
  int j;
  int k;
  int loop_ub;
  int loop_ub_tmp;
  unsigned int row;
  int y2;
  unsigned int *Y_pairs_data;
  Xwp_data = Xwp->data;
  theta_data = theta->data;
  loop_ub = theta->size[0];
  i = b_I->size[0] * b_I->size[1];
  b_I->size[0] = theta->size[0];
  b_I->size[1] = theta->size[0];
  emxEnsureCapacity_real_T(b_I, i);
  I_data = b_I->data;
  loop_ub_tmp = theta->size[0] * theta->size[0];
  for (i = 0; i < loop_ub_tmp; i++) {
    I_data[i] = 0.0;
  }
  n_outcomes_tmp = (double)K * (double)K;
  emxInit_uint32_T(&Y_pairs, 2);
  i = (int)n_outcomes_tmp;
  i1 = Y_pairs->size[0] * Y_pairs->size[1];
  Y_pairs->size[0] = (int)n_outcomes_tmp;
  Y_pairs->size[1] = 2;
  emxEnsureCapacity_uint32_T(Y_pairs, i1);
  Y_pairs_data = Y_pairs->data;
  loop_ub_tmp = (int)n_outcomes_tmp << 1;
  for (i1 = 0; i1 < loop_ub_tmp; i1++) {
    Y_pairs_data[i1] = 0U;
  }
  row = 1U;
  for (b_y1 = 0; b_y1 < K; b_y1++) {
    for (y2 = 0; y2 < K; y2++) {
      loop_ub_tmp = (int)(row + (unsigned int)y2) - 1;
      Y_pairs_data[loop_ub_tmp] = (unsigned int)b_y1;
      Y_pairs_data[loop_ub_tmp + Y_pairs->size[0]] = (unsigned int)y2;
    }
    if (K - 1 >= 0) {
      row += (unsigned int)K;
    }
  }
  i1 = Xwp->size[0];
  emxInit_real_T(&X_pair, 2);
  emxInit_real_T(&Hess, 2);
  emxInit_real_T(&x_pp, 1);
  emxInit_real_T(&x_pm, 1);
  emxInit_real_T(&x_mp, 1);
  emxInit_real_T(&x_mm, 1);
  for (b_i = 0; b_i <= i1 - 2; b_i++) {
    b_y1 = Xwp->size[0] - b_i;
    for (j = 0; j <= b_y1 - 2; j++) {
      y2 = b_i + j;
      i2 = X_pair->size[0] * X_pair->size[1];
      X_pair->size[0] = 2;
      loop_ub_tmp = Xwp->size[1];
      X_pair->size[1] = Xwp->size[1];
      emxEnsureCapacity_real_T(X_pair, i2);
      X_pair_data = X_pair->data;
      for (i2 = 0; i2 < loop_ub_tmp; i2++) {
        X_pair_data[2 * i2] = Xwp_data[b_i + Xwp->size[0] * i2];
        X_pair_data[2 * i2 + 1] = Xwp_data[(y2 + Xwp->size[0] * i2) + 1];
      }
      for (k = 0; k < i; k++) {
        double y_pair[2];
        double f0;
        y_pair[0] = Y_pairs_data[k];
        y_pair[1] = Y_pairs_data[k + Y_pairs->size[0]];
        n_outcomes_tmp =
            evaluate_copula_pmf(y_pair, X_pair, theta, K, q, type,
                                lambda_fixed_data, lambda_fixed_size);
        i2 = Hess->size[0] * Hess->size[1];
        Hess->size[0] = loop_ub;
        Hess->size[1] = loop_ub;
        emxEnsureCapacity_real_T(Hess, i2);
        X_pair_data = Hess->data;
        f0 = log(n_outcomes_tmp);
        for (y2 = 0; y2 < loop_ub; y2++) {
          for (loop_ub_tmp = 0; loop_ub_tmp < loop_ub; loop_ub_tmp++) {
            if (y2 == loop_ub_tmp) {
              double f1;
              i2 = x_pp->size[0];
              x_pp->size[0] = loop_ub;
              emxEnsureCapacity_real_T(x_pp, i2);
              x_pp_data = x_pp->data;
              for (i2 = 0; i2 < loop_ub; i2++) {
                x_pp_data[i2] = theta_data[i2];
              }
              x_pp_data[y2] = theta_data[y2] + 0.0001;
              f1 = log(evaluate_copula_pmf(y_pair, X_pair, x_pp, K, q, type,
                                           lambda_fixed_data,
                                           lambda_fixed_size));
              i2 = x_pp->size[0];
              x_pp->size[0] = loop_ub;
              emxEnsureCapacity_real_T(x_pp, i2);
              x_pp_data = x_pp->data;
              for (i2 = 0; i2 < loop_ub; i2++) {
                x_pp_data[i2] = theta_data[i2];
              }
              x_pp_data[y2] = theta_data[y2] - 0.0001;
              X_pair_data[y2 + Hess->size[0] * loop_ub_tmp] =
                  ((f1 - 2.0 * f0) +
                   log(evaluate_copula_pmf(y_pair, X_pair, x_pp, K, q, type,
                                           lambda_fixed_data,
                                           lambda_fixed_size))) /
                  1.0E-8;
            } else {
              i2 = x_pp->size[0];
              x_pp->size[0] = loop_ub;
              emxEnsureCapacity_real_T(x_pp, i2);
              x_pp_data = x_pp->data;
              i2 = x_pm->size[0];
              x_pm->size[0] = loop_ub;
              emxEnsureCapacity_real_T(x_pm, i2);
              x_pm_data = x_pm->data;
              i2 = x_mp->size[0];
              x_mp->size[0] = loop_ub;
              emxEnsureCapacity_real_T(x_mp, i2);
              x_mp_data = x_mp->data;
              i2 = x_mm->size[0];
              x_mm->size[0] = loop_ub;
              emxEnsureCapacity_real_T(x_mm, i2);
              x_mm_data = x_mm->data;
              for (i2 = 0; i2 < loop_ub; i2++) {
                x_pp_data[i2] = theta_data[i2];
                x_pm_data[i2] = theta_data[i2];
                x_mp_data[i2] = theta_data[i2];
                x_mm_data[i2] = theta_data[i2];
              }
              x_pp_data[y2] = theta_data[y2] + 0.0001;
              x_pp_data[loop_ub_tmp] += 0.0001;
              x_pm_data[y2] = theta_data[y2] + 0.0001;
              x_pm_data[loop_ub_tmp] -= 0.0001;
              x_mp_data[y2] = theta_data[y2] - 0.0001;
              x_mp_data[loop_ub_tmp] += 0.0001;
              x_mm_data[y2] = theta_data[y2] - 0.0001;
              x_mm_data[loop_ub_tmp] -= 0.0001;
              X_pair_data[y2 + Hess->size[0] * loop_ub_tmp] =
                  (((log(evaluate_copula_pmf(y_pair, X_pair, x_pp, K, q, type,
                                             lambda_fixed_data,
                                             lambda_fixed_size)) -
                     log(evaluate_copula_pmf(y_pair, X_pair, x_pm, K, q, type,
                                             lambda_fixed_data,
                                             lambda_fixed_size))) -
                    log(evaluate_copula_pmf(y_pair, X_pair, x_mp, K, q, type,
                                            lambda_fixed_data,
                                            lambda_fixed_size))) +
                   log(evaluate_copula_pmf(y_pair, X_pair, x_mm, K, q, type,
                                           lambda_fixed_data,
                                           lambda_fixed_size))) /
                  4.0E-8;
            }
          }
        }
        if ((b_I->size[0] == Hess->size[0]) &&
            (b_I->size[1] == Hess->size[1])) {
          loop_ub_tmp = b_I->size[0] * b_I->size[1];
          for (i2 = 0; i2 < loop_ub_tmp; i2++) {
            I_data[i2] += n_outcomes_tmp * -X_pair_data[i2];
          }
        } else {
          binary_expand_op_12(b_I, n_outcomes_tmp, Hess);
          I_data = b_I->data;
        }
      }
    }
  }
  emxFree_real_T(&x_mm);
  emxFree_real_T(&x_mp);
  emxFree_real_T(&x_pm);
  emxFree_real_T(&x_pp);
  emxFree_real_T(&Hess);
  emxFree_real_T(&X_pair);
  emxFree_uint32_T(&Y_pairs);
  /*  Weight the per-block pairwise accumulation by 1/(n_sub-1), the */
  /*  standard composite-likelihood weighting for unequal cluster sizes */
  /*  (Varin, Reid & Firth 2011). Design-independent constant for balanced */
  /*  blocks, so design selection is unchanged. */
  if (Xwp->size[0] > 1) {
    loop_ub = b_I->size[0] * b_I->size[1];
    for (i = 0; i < loop_ub; i++) {
      I_data[i] /= (double)Xwp->size[0] - 1.0;
    }
  }
}

/*
 * Arguments    : const emxArray_real_T *y
 *                const emxArray_real_T *xb
 *                const emxArray_real_T *alpha
 *                double lam
 *                double type
 *                int K
 * Return Type  : double
 */
static double b_copula_pmf_eta(const emxArray_real_T *y,
                               const emxArray_real_T *xb,
                               const emxArray_real_T *alpha, double lam,
                               double type, int K)
{
  emxArray_int8_T *W_current;
  emxArray_uint32_T *active_idx;
  const double *alpha_data;
  const double *xb_data;
  const double *y_data;
  double pr;
  int b_i;
  int bit;
  int i;
  int k_idx;
  unsigned int *active_idx_data;
  signed char *W_current_data;
  alpha_data = alpha->data;
  xb_data = xb->data;
  y_data = y->data;
  emxInit_uint32_T(&active_idx, 1);
  emxInit_int8_T(&W_current);
  if (type == 0.0) {
    int i1;
    int n_tmp;
    unsigned int num_active;
    n_tmp = y->size[0];
    num_active = 0U;
    i = active_idx->size[0];
    active_idx->size[0] = y->size[0];
    emxEnsureCapacity_uint32_T(active_idx, i);
    active_idx_data = active_idx->data;
    for (i = 0; i < n_tmp; i++) {
      active_idx_data[i] = 0U;
    }
    for (bit = 0; bit < n_tmp; bit++) {
      if (y_data[bit] > 0.0) {
        num_active++;
        active_idx_data[(int)num_active - 1] = (unsigned int)(bit + 1);
      }
    }
    pr = 0.0;
    i = (int)rt_powd_snf(2.0, num_active);
    i1 = (int)num_active;
    for (b_i = 0; b_i < i; b_i++) {
      double TERM1;
      double temp;
      double w_sum;
      bool exitg1;
      bool skip;
      temp = ((double)b_i + 1.0) - 1.0;
      bit = W_current->size[0];
      W_current->size[0] = n_tmp;
      emxEnsureCapacity_int8_T(W_current, bit);
      W_current_data = W_current->data;
      for (bit = 0; bit < n_tmp; bit++) {
        W_current_data[bit] = 0;
      }
      w_sum = 0.0;
      for (k_idx = 0; k_idx < i1; k_idx++) {
        if (temp == 0.0) {
          bit = 0;
        } else {
          bit = (int)fmod(temp, 2.0);
        }
        W_current_data[(int)active_idx_data[((int)num_active - k_idx) - 1] -
                       1] = (signed char)bit;
        w_sum += (double)bit;
        temp /= 2.0;
        temp = floor(temp);
      }
      TERM1 = 1.0;
      skip = false;
      bit = 0;
      exitg1 = false;
      while ((!exitg1) && (bit <= n_tmp - 1)) {
        temp = y_data[bit] - (double)W_current_data[bit];
        if (temp < 0.0) {
          temp = 0.0;
        } else if (temp >= (double)K - 1.0) {
          temp = 1.0;
        } else {
          temp =
              1.0 /
              (exp(-(alpha_data[(int)(temp + 1.0) - 1] + xb_data[bit])) + 1.0);
        }
        if (temp < 1.0E-10) {
          skip = true;
          exitg1 = true;
        } else {
          TERM1 *= exp(-lam * temp) - 1.0;
          bit++;
        }
      }
      if (!skip) {
        pr += rt_powd_snf(-1.0, w_sum) *
              (-(1.0 / lam) *
               log(TERM1 / rt_powd_snf(exp(-lam) - 1.0, (double)n_tmp - 1.0) +
                   1.0));
      }
    }
  } else {
    int i1;
    int n_tmp;
    unsigned int num_active;
    n_tmp = y->size[0];
    num_active = 0U;
    i = active_idx->size[0];
    active_idx->size[0] = y->size[0];
    emxEnsureCapacity_uint32_T(active_idx, i);
    active_idx_data = active_idx->data;
    for (i = 0; i < n_tmp; i++) {
      active_idx_data[i] = 0U;
    }
    for (bit = 0; bit < n_tmp; bit++) {
      if (y_data[bit] > 0.0) {
        num_active++;
        active_idx_data[(int)num_active - 1] = (unsigned int)(bit + 1);
      }
    }
    pr = 0.0;
    i = (int)rt_powd_snf(2.0, num_active);
    i1 = (int)num_active;
    for (b_i = 0; b_i < i; b_i++) {
      double TERM1;
      double temp;
      double w_sum;
      bool exitg1;
      bool skip;
      temp = ((double)b_i + 1.0) - 1.0;
      bit = W_current->size[0];
      W_current->size[0] = n_tmp;
      emxEnsureCapacity_int8_T(W_current, bit);
      W_current_data = W_current->data;
      for (bit = 0; bit < n_tmp; bit++) {
        W_current_data[bit] = 0;
      }
      w_sum = 0.0;
      for (k_idx = 0; k_idx < i1; k_idx++) {
        if (temp == 0.0) {
          bit = 0;
        } else {
          bit = (int)fmod(temp, 2.0);
        }
        W_current_data[(int)active_idx_data[((int)num_active - k_idx) - 1] -
                       1] = (signed char)bit;
        w_sum += (double)bit;
        temp /= 2.0;
        temp = floor(temp);
      }
      TERM1 = 0.0;
      skip = false;
      bit = 0;
      exitg1 = false;
      while ((!exitg1) && (bit <= n_tmp - 1)) {
        temp = y_data[bit] - (double)W_current_data[bit];
        if (temp < 0.0) {
          temp = 0.0;
        } else if (temp >= (double)K - 1.0) {
          temp = 1.0;
        } else {
          temp =
              1.0 /
              (exp(-(alpha_data[(int)(temp + 1.0) - 1] + xb_data[bit])) + 1.0);
        }
        if (temp < 1.0E-10) {
          skip = true;
          exitg1 = true;
        } else {
          TERM1 += rt_powd_snf(temp, -lam);
          bit++;
        }
      }
      if (!skip) {
        pr += rt_powd_snf(-1.0, w_sum) *
              rt_powd_snf(fmax(TERM1 - ((double)n_tmp - 1.0), 0.0), -1.0 / lam);
      }
    }
  }
  emxFree_int8_T(&W_current);
  emxFree_uint32_T(&active_idx);
  return fmax(pr, 2.2204460492503131E-16);
}

/*
 * Arguments    : emxArray_real_T *in1
 *                int in2
 *                const emxArray_real_T *in3
 * Return Type  : void
 */
static void binary_expand_op(emxArray_real_T *in1, int in2,
                             const emxArray_real_T *in3)
{
  emxArray_real_T *b_in1;
  const double *in3_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int in1_idx_0_tmp;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in1_data = in1->data;
  in1_idx_0_tmp = in1->size[0];
  emxInit_real_T(&b_in1, 1);
  i = b_in1->size[0];
  b_in1->size[0] = in1_idx_0_tmp;
  emxEnsureCapacity_real_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < in1_idx_0_tmp; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0 + in1->size[0] * in2] +
                    in3_data[i * stride_1_0];
  }
  for (i = 0; i < in1_idx_0_tmp; i++) {
    in1_data[i + in1->size[0] * (in2 + 1)] = b_in1_data[i];
  }
  emxFree_real_T(&b_in1);
}

/*
 * Arguments    : emxArray_real_T *in1
 *                const emxArray_real_T *in2
 *                int in3
 *                const emxArray_real_T *in4
 * Return Type  : void
 */
static void binary_expand_op_10(emxArray_real_T *in1,
                                const emxArray_real_T *in2, int in3,
                                const emxArray_real_T *in4)
{
  emxArray_real_T *b_in1;
  emxArray_real_T *b_in4;
  const double *in2_data;
  const double *in4_data;
  double b_in2;
  double *b_in1_data;
  double *b_in4_data;
  double *in1_data;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0_tmp;
  in4_data = in4->data;
  in2_data = in2->data;
  in1_data = in1->data;
  b_in2 = in2_data[in3];
  emxInit_real_T(&b_in4, 2);
  loop_ub = in4->size[0];
  i = b_in4->size[0] * b_in4->size[1];
  b_in4->size[0] = loop_ub;
  b_in4->size[1] = loop_ub;
  emxEnsureCapacity_real_T(b_in4, i);
  b_in4_data = b_in4->data;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in4_data[i1 + b_in4->size[0] * i] =
          in4_data[i1 + in4->size[0] * in3] * in4_data[i + in4->size[0] * in3];
    }
  }
  emxInit_real_T(&b_in1, 2);
  if (b_in4->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = b_in4->size[0];
  }
  i = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (b_in4->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = b_in4->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0_tmp = (b_in4->size[0] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          in1_data[i1 * stride_0_0 + in1->size[0] * aux_0_1] +
          b_in2 * b_in4_data[i1 * stride_1_0_tmp + b_in4->size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_0_tmp;
    aux_0_1 += stride_0_1;
  }
  emxFree_real_T(&b_in4);
  i = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, i);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(&b_in1);
}

/*
 * Arguments    : emxArray_real_T *in1
 *                double in2
 *                const emxArray_real_T *in3
 * Return Type  : void
 */
static void binary_expand_op_12(emxArray_real_T *in1, double in2,
                                const emxArray_real_T *in3)
{
  emxArray_real_T *b_in1;
  const double *in3_data;
  double *b_in1_data;
  double *in1_data;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in3_data = in3->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in3->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  i = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in3->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in3->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in3->size[0] != 1);
  stride_1_1 = (in3->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          in1_data[i1 * stride_0_0 + in1->size[0] * aux_0_1] +
          in2 * -in3_data[i1 * stride_1_0 + in3->size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  i = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, i);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(&b_in1);
}

/*
 * Arguments    : double in1_data[]
 *                int in1_size[2]
 *                const emxArray_real_T *in2
 *                int in3
 *                const emxArray_real_T *in4
 *                double in5
 *                int in6
 *                int in7
 * Return Type  : void
 */
static void binary_expand_op_2(double in1_data[], int in1_size[2],
                               const emxArray_real_T *in2, int in3,
                               const emxArray_real_T *in4, double in5, int in6,
                               int in7)
{
  const double *in2_data;
  const double *in4_data;
  int i;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  in4_data = in4->data;
  in2_data = in2->data;
  in1_size[0] = 1;
  i = (in7 - in6) + 1;
  if (i == 1) {
    loop_ub = in2->size[1];
  } else {
    loop_ub = i;
  }
  in1_size[1] = loop_ub;
  stride_0_1 = (in2->size[1] != 1);
  stride_1_1 = (i != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] =
        in2_data[in3 + in2->size[0] * (i * stride_0_1)] -
        in4_data[((int)in5 + in4->size[0] * (in6 + i * stride_1_1)) - 1];
  }
}

/*
 * Arguments    : double in1_data[]
 *                int in1_size[2]
 *                const emxArray_real_T *in2
 *                int in3
 *                const emxArray_real_T *in4
 *                double in5
 *                int in6
 * Return Type  : void
 */
static void binary_expand_op_3(double in1_data[], int in1_size[2],
                               const emxArray_real_T *in2, int in3,
                               const emxArray_real_T *in4, double in5, int in6)
{
  const double *in2_data;
  const double *in4_data;
  int i;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  in4_data = in4->data;
  in2_data = in2->data;
  in1_size[0] = 1;
  if (in6 + 1 == 1) {
    loop_ub = in2->size[1];
  } else {
    loop_ub = in6 + 1;
  }
  in1_size[1] = loop_ub;
  stride_0_1 = (in2->size[1] != 1);
  stride_1_1 = (in6 + 1 != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = in2_data[in3 + in2->size[0] * (i * stride_0_1)] -
                  in4_data[((int)in5 + in4->size[0] * (i * stride_1_1)) - 1];
  }
}

/*
 * Arguments    : emxArray_real_T *in1
 *                int in2
 *                const emxArray_real_T *in3
 *                const emxArray_real_T *in4
 * Return Type  : void
 */
static void binary_expand_op_4(emxArray_real_T *in1, int in2,
                               const emxArray_real_T *in3,
                               const emxArray_real_T *in4)
{
  const double *in3_data;
  const double *in4_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in4_data = in4->data;
  in3_data = in3->data;
  in1_data = in1->data;
  stride_0_0 = (in3->size[0] != 1);
  stride_1_0 = (in4->size[0] != 1);
  loop_ub = in1->size[0];
  for (i = 0; i < loop_ub; i++) {
    in1_data[i + in1->size[0] * in2] =
        in3_data[i * stride_0_0] + in4_data[i * stride_1_0];
  }
}

/*
 * Arguments    : emxArray_real_T *in1
 *                const emxArray_real_T *in2
 *                const emxArray_real_T *in3
 * Return Type  : void
 */
static void binary_expand_op_5(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const emxArray_real_T *in3)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  const double *in3_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  int stride_2_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in3->size[0] == 1) {
    i = in2->size[0];
  } else {
    i = in3->size[0];
  }
  if (i == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = i;
  }
  i = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_2_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] *
                    (in2_data[i * stride_1_0] - in3_data[i * stride_2_0]);
  }
  i = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, i);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_real_T(&b_in1);
}

/*
 * Arguments    : emxArray_real_T *in1
 *                double in2
 *                const emxArray_real_T *in3
 * Return Type  : void
 */
static void binary_expand_op_6(emxArray_real_T *in1, double in2,
                               const emxArray_real_T *in3)
{
  emxArray_real_T *b_in1;
  const double *in3_data;
  double *b_in1_data;
  double *in1_data;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in3_data = in3->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in3->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  i = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in3->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in3->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in3->size[0] != 1);
  stride_1_1 = (in3->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          in1_data[i1 * stride_0_0 + in1->size[0] * aux_0_1] +
          in2 * in3_data[i1 * stride_1_0 + in3->size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  i = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, i);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(&b_in1);
}

/*
 * Arguments    : emxArray_real_T *in1
 *                const emxArray_real_T *in2
 *                double in3
 *                const emxArray_real_T *in4
 *                const emxArray_real_T *in5
 * Return Type  : void
 */
static void binary_expand_op_8(emxArray_real_T *in1, const emxArray_real_T *in2,
                               double in3, const emxArray_real_T *in4,
                               const emxArray_real_T *in5)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  const double *in4_data;
  double *b_in2_data;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in4_data = in4->data;
  in2_data = in2->data;
  emxInit_real_T(&b_in2, 2);
  if (in4->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in4->size[0];
  }
  i = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  if (in4->size[1] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in4->size[1];
  }
  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in2, i);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in4->size[0] != 1);
  stride_1_1 = (in4->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] =
          in2_data[i1 * stride_0_0 + in2->size[0] * aux_0_1] +
          in3 * in4_data[i1 * stride_1_0 + in4->size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  mldivide(b_in2, in5, in1);
  emxFree_real_T(&b_in2);
}

/*
 * Arguments    : emxArray_real_T *in1
 *                double in2
 *                const emxArray_real_T *in3
 * Return Type  : void
 */
static void binary_expand_op_9(emxArray_real_T *in1, double in2,
                               const emxArray_real_T *in3)
{
  emxArray_real_T *b_in1;
  emxArray_real_T *b_in3;
  const double *in3_data;
  double *b_in1_data;
  double *b_in3_data;
  double *in1_data;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0_tmp;
  in3_data = in3->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in3, 2);
  loop_ub = in3->size[0];
  i = b_in3->size[0] * b_in3->size[1];
  b_in3->size[0] = loop_ub;
  b_in3->size[1] = loop_ub;
  emxEnsureCapacity_real_T(b_in3, i);
  b_in3_data = b_in3->data;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in3_data[i1 + b_in3->size[0] * i] = in3_data[i1] * in3_data[i];
    }
  }
  emxInit_real_T(&b_in1, 2);
  if (b_in3->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = b_in3->size[0];
  }
  i = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (b_in3->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = b_in3->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0_tmp = (b_in3->size[0] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          in1_data[i1 * stride_0_0 + in1->size[0] * aux_0_1] +
          in2 * b_in3_data[i1 * stride_1_0_tmp + b_in3->size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_0_tmp;
    aux_0_1 += stride_0_1;
  }
  emxFree_real_T(&b_in3);
  i = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, i);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(&b_in1);
}

/*
 * Arguments    : const double wp_lev_data[]
 *                const int wp_lev_size[2]
 *                const double sp_lev_data[]
 *                const int sp_lev_size[2]
 *                const emxArray_cell_wrap_0 *modelTerms
 *                emxArray_real_T *xrow
 * Return Type  : void
 */
static void
build_model_row(const double wp_lev_data[], const int wp_lev_size[2],
                const double sp_lev_data[], const int sp_lev_size[2],
                const emxArray_cell_wrap_0 *modelTerms, emxArray_real_T *xrow)
{
  const cell_wrap_0 *modelTerms_data;
  double factor_lev_data[40];
  double *xrow_data;
  int i;
  int k;
  int loop_ub;
  int t;
  modelTerms_data = modelTerms->data;
  loop_ub = wp_lev_size[1];
  if (loop_ub - 1 >= 0) {
    memcpy(&factor_lev_data[0], &wp_lev_data[0],
           (unsigned int)loop_ub * sizeof(double));
  }
  loop_ub = sp_lev_size[1];
  for (i = 0; i < loop_ub; i++) {
    factor_lev_data[i + wp_lev_size[1]] = sp_lev_data[i];
  }
  i = xrow->size[0] * xrow->size[1];
  xrow->size[0] = 1;
  loop_ub = modelTerms->size[1];
  xrow->size[1] = modelTerms->size[1];
  emxEnsureCapacity_real_T(xrow, i);
  xrow_data = xrow->data;
  for (t = 0; t < loop_ub; t++) {
    i = modelTerms_data[t].f1->size[1];
    if (i == 0) {
      xrow_data[t] = 1.0;
    } else {
      double prod_val;
      prod_val = 1.0;
      for (k = 0; k < i; k++) {
        prod_val *= factor_lev_data[(int)modelTerms_data[t].f1->data[k] - 1];
      }
      xrow_data[t] = prod_val;
    }
  }
}

/*
 * Arguments    : const emxArray_real_T *theta
 *                const emxArray_real_T *Xwp
 *                int K
 *                double q
 *                double type
 *                const double lambda_fixed_data[]
 *                const int lambda_fixed_size[2]
 *                emxArray_real_T *b_I
 * Return Type  : void
 */
static void c_computeFisher_Copula(const emxArray_real_T *theta,
                                   const emxArray_real_T *Xwp, int K, double q,
                                   double type,
                                   const double lambda_fixed_data[],
                                   const int lambda_fixed_size[2],
                                   emxArray_real_T *b_I)
{
  emxArray_real_T *PrY;
  emxArray_real_T *Scores;
  emxArray_real_T *W_current;
  emxArray_real_T *allY;
  emxArray_real_T *alpha0;
  emxArray_real_T *beta;
  emxArray_real_T *d_eta;
  emxArray_real_T *r;
  emxArray_real_T *r1;
  emxArray_real_T *xb;
  emxArray_real_T *xb0;
  emxArray_real_T *y;
  const double *Xwp_data;
  const double *theta_data;
  double b_lam;
  double lam;
  double num;
  double temp;
  double *I_data;
  double *PrY_data;
  double *Scores_data;
  double *W_current_data;
  double *allY_data;
  double *beta_data;
  double *r2;
  double *xb_data;
  double *y_data;
  int b_i;
  int b_loop_ub;
  int bit;
  int c_i;
  int c_loop_ub;
  int d_loop_ub;
  int e_loop_ub;
  int f_loop_ub;
  int g_loop_ub;
  int h_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int i5;
  int j;
  int loop_ub;
  bool skip;
  Xwp_data = Xwp->data;
  theta_data = theta->data;
  loop_ub = theta->size[0];
  i = b_I->size[0] * b_I->size[1];
  b_I->size[0] = theta->size[0];
  b_I->size[1] = theta->size[0];
  emxEnsureCapacity_real_T(b_I, i);
  I_data = b_I->data;
  b_loop_ub = theta->size[0] * theta->size[0];
  for (i = 0; i < b_loop_ub; i++) {
    I_data[i] = 0.0;
  }
  bit = Xwp->size[0] - 1;
  num = rt_powd_snf(K, Xwp->size[0]);
  b_loop_ub = (int)rt_powd_snf(K, Xwp->size[0]);
  emxInit_real_T(&allY, 2);
  i = allY->size[0] * allY->size[1];
  allY->size[0] = (int)num;
  c_loop_ub = Xwp->size[0];
  allY->size[1] = Xwp->size[0];
  emxEnsureCapacity_real_T(allY, i);
  allY_data = allY->data;
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    temp = ((double)b_i + 1.0) - 1.0;
    for (j = 0; j <= bit; j++) {
      allY_data[b_i + allY->size[0] * (bit - j)] = b_mod(temp, K);
      temp /= (double)K;
      temp = floor(temp);
    }
  }
  emxInit_real_T(&PrY, 1);
  i = PrY->size[0];
  PrY->size[0] = (int)num;
  emxEnsureCapacity_real_T(PrY, i);
  PrY_data = PrY->data;
  emxInit_real_T(&Scores, 2);
  i = Scores->size[0] * Scores->size[1];
  Scores->size[0] = theta->size[0];
  Scores->size[1] = (int)num;
  emxEnsureCapacity_real_T(Scores, i);
  Scores_data = Scores->data;
  if (allY->size[0] - 1 >= 0) {
    d_loop_ub = Xwp->size[0];
    num = ((double)K - 1.0) + q;
    if (((double)K - 1.0) + 1.0 > num) {
      i1 = 0;
      i2 = 0;
    } else {
      i1 = (int)(((double)K - 1.0) + 1.0) - 1;
      i2 = (int)num;
    }
    e_loop_ub = i2 - i1;
    skip = ((lambda_fixed_size[0] == 0) || (lambda_fixed_size[1] == 0));
    if (skip) {
      lam = theta_data[theta->size[0] - 1];
    } else {
      lam = lambda_fixed_data[0];
    }
    f_loop_ub = theta->size[0];
    if ((double)K - 1.0 < 1.0) {
      g_loop_ub = 0;
    } else {
      g_loop_ub = K - 1;
    }
    if (((double)K - 1.0) + 1.0 > num) {
      i3 = 0;
      i4 = 0;
    } else {
      i3 = (int)(((double)K - 1.0) + 1.0) - 1;
      i4 = (int)num;
    }
    if (skip) {
      b_lam = theta_data[theta->size[0] - 1];
    } else {
      b_lam = lambda_fixed_data[0];
    }
    h_loop_ub = i4 - i3;
  }
  emxInit_real_T(&y, 1);
  emxInit_real_T(&r, 1);
  emxInit_real_T(&alpha0, 1);
  emxInit_real_T(&xb0, 1);
  emxInit_real_T(&d_eta, 1);
  emxInit_real_T(&beta, 1);
  emxInit_real_T(&xb, 1);
  emxInit_real_T(&W_current, 1);
  emxInit_real_T(&r1, 1);
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    double pr;
    i = y->size[0];
    y->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(y, i);
    y_data = y->data;
    for (i = 0; i < d_loop_ub; i++) {
      y_data[i] = allY_data[b_i + allY->size[0] * i];
    }
    i = beta->size[0];
    beta->size[0] = i2 - i1;
    emxEnsureCapacity_real_T(beta, i);
    beta_data = beta->data;
    for (i = 0; i < e_loop_ub; i++) {
      beta_data[i] = theta_data[i1 + i];
    }
    if (type == 0.0) {
      unsigned int num_active;
      b_mtimes(Xwp, beta, xb);
      xb_data = xb->data;
      num_active = 0U;
      i = beta->size[0];
      beta->size[0] = c_loop_ub;
      emxEnsureCapacity_real_T(beta, i);
      beta_data = beta->data;
      for (i = 0; i < c_loop_ub; i++) {
        beta_data[i] = 0.0;
      }
      for (j = 0; j < c_loop_ub; j++) {
        if (y_data[j] > 0.0) {
          num_active++;
          beta_data[(int)num_active - 1] = (double)j + 1.0;
        }
      }
      pr = 0.0;
      i = (int)rt_powd_snf(2.0, num_active);
      i5 = (int)num_active;
      for (c_i = 0; c_i < i; c_i++) {
        double w_sum;
        bool exitg1;
        temp = ((double)c_i + 1.0) - 1.0;
        j = W_current->size[0];
        W_current->size[0] = c_loop_ub;
        emxEnsureCapacity_real_T(W_current, j);
        W_current_data = W_current->data;
        for (j = 0; j < c_loop_ub; j++) {
          W_current_data[j] = 0.0;
        }
        w_sum = 0.0;
        for (j = 0; j < i5; j++) {
          if (temp == 0.0) {
            bit = 0;
          } else {
            bit = (int)fmod(temp, 2.0);
          }
          W_current_data[(int)beta_data[((int)num_active - j) - 1] - 1] = bit;
          w_sum += (double)bit;
          temp /= 2.0;
          temp = floor(temp);
        }
        temp = 1.0;
        skip = false;
        j = 0;
        exitg1 = false;
        while ((!exitg1) && (j <= c_loop_ub - 1)) {
          num = y_data[j] - W_current_data[j];
          if (num < 0.0) {
            num = 0.0;
          } else if (num >= (double)K - 1.0) {
            num = 1.0;
          } else {
            num = 1.0 /
                  (exp(-(theta_data[(int)(num + 1.0) - 1] + xb_data[j])) + 1.0);
          }
          if (num < 1.0E-10) {
            skip = true;
            exitg1 = true;
          } else {
            temp *= exp(-lam * num) - 1.0;
            j++;
          }
        }
        if (!skip) {
          pr +=
              rt_powd_snf(-1.0, w_sum) *
              (-(1.0 / lam) * log(temp / rt_powd_snf(exp(-lam) - 1.0,
                                                     (double)c_loop_ub - 1.0) +
                                  1.0));
        }
      }
    } else {
      unsigned int num_active;
      b_mtimes(Xwp, beta, xb);
      xb_data = xb->data;
      num_active = 0U;
      i = beta->size[0];
      beta->size[0] = c_loop_ub;
      emxEnsureCapacity_real_T(beta, i);
      beta_data = beta->data;
      for (i = 0; i < c_loop_ub; i++) {
        beta_data[i] = 0.0;
      }
      for (j = 0; j < c_loop_ub; j++) {
        if (y_data[j] > 0.0) {
          num_active++;
          beta_data[(int)num_active - 1] = (double)j + 1.0;
        }
      }
      pr = 0.0;
      i = (int)rt_powd_snf(2.0, num_active);
      i5 = (int)num_active;
      for (c_i = 0; c_i < i; c_i++) {
        double w_sum;
        bool exitg1;
        temp = ((double)c_i + 1.0) - 1.0;
        j = W_current->size[0];
        W_current->size[0] = c_loop_ub;
        emxEnsureCapacity_real_T(W_current, j);
        W_current_data = W_current->data;
        for (j = 0; j < c_loop_ub; j++) {
          W_current_data[j] = 0.0;
        }
        w_sum = 0.0;
        for (j = 0; j < i5; j++) {
          if (temp == 0.0) {
            bit = 0;
          } else {
            bit = (int)fmod(temp, 2.0);
          }
          W_current_data[(int)beta_data[((int)num_active - j) - 1] - 1] = bit;
          w_sum += (double)bit;
          temp /= 2.0;
          temp = floor(temp);
        }
        temp = 0.0;
        skip = false;
        j = 0;
        exitg1 = false;
        while ((!exitg1) && (j <= c_loop_ub - 1)) {
          num = y_data[j] - W_current_data[j];
          if (num < 0.0) {
            num = 0.0;
          } else if (num >= (double)K - 1.0) {
            num = 1.0;
          } else {
            num = 1.0 /
                  (exp(-(theta_data[(int)(num + 1.0) - 1] + xb_data[j])) + 1.0);
          }
          if (num < 1.0E-10) {
            skip = true;
            exitg1 = true;
          } else {
            temp += rt_powd_snf(num, -lam);
            j++;
          }
        }
        if (!skip) {
          pr += rt_powd_snf(-1.0, w_sum) *
                rt_powd_snf(fmax(temp - ((double)c_loop_ub - 1.0), 0.0),
                            -1.0 / lam);
        }
      }
    }
    PrY_data[b_i] = fmax(pr, 2.2204460492503131E-16);
    /*  Lemma-1 chain-rule score over min(p, n_sub+K-1) effective coordinates */
    /*  (the n_sub linear predictors of the term -- 2 for a PCL pair -- and the
     * K-1 */
    /*  cutpoints), mapped to theta by the chain rule. Reproduces the
     * all-parameter */
    /*  finite-difference score exactly. */
    i = r->size[0];
    r->size[0] = loop_ub;
    emxEnsureCapacity_real_T(r, i);
    r2 = r->data;
    for (i = 0; i < f_loop_ub; i++) {
      r2[i] = 0.0;
    }
    i = alpha0->size[0];
    alpha0->size[0] = g_loop_ub;
    emxEnsureCapacity_real_T(alpha0, i);
    y_data = alpha0->data;
    for (i = 0; i < g_loop_ub; i++) {
      y_data[i] = theta_data[i];
    }
    bit = i4 - i3;
    i = beta->size[0];
    beta->size[0] = bit;
    emxEnsureCapacity_real_T(beta, i);
    beta_data = beta->data;
    for (i = 0; i < h_loop_ub; i++) {
      beta_data[i] = theta_data[i3 + i];
    }
    b_mtimes(Xwp, beta, xb0);
    y_data = xb0->data;
    for (j = 0; j <= K - 2; j++) {
      i = beta->size[0];
      beta->size[0] = g_loop_ub;
      emxEnsureCapacity_real_T(beta, i);
      beta_data = beta->data;
      i = W_current->size[0];
      W_current->size[0] = g_loop_ub;
      emxEnsureCapacity_real_T(W_current, i);
      W_current_data = W_current->data;
      for (i = 0; i < g_loop_ub; i++) {
        beta_data[i] = theta_data[i];
        W_current_data[i] = theta_data[i];
      }
      beta_data[j] = theta_data[j] + 0.0001;
      W_current_data[j] = theta_data[j] - 0.0001;
      r2[j] =
          (log(fmax(b_copula_pmf_eta(y, xb0, beta, b_lam, type, K), 1.0E-16)) -
           log(fmax(b_copula_pmf_eta(y, xb0, W_current, b_lam, type, K),
                    1.0E-16))) /
          0.0002;
    }
    if (q <= Xwp->size[0]) {
      i = (int)q;
      for (j = 0; j < i; j++) {
        i5 = beta->size[0];
        beta->size[0] = bit;
        emxEnsureCapacity_real_T(beta, i5);
        beta_data = beta->data;
        for (i5 = 0; i5 < bit; i5++) {
          beta_data[i5] = theta_data[i3 + i5];
        }
        num = theta_data[i3 + j];
        beta_data[j] = num + 0.0001;
        i5 = W_current->size[0];
        W_current->size[0] = bit;
        emxEnsureCapacity_real_T(W_current, i5);
        W_current_data = W_current->data;
        for (i5 = 0; i5 < bit; i5++) {
          W_current_data[i5] = theta_data[i3 + i5];
        }
        W_current_data[j] = num - 0.0001;
        b_mtimes(Xwp, beta, r1);
        b_mtimes(Xwp, W_current, xb);
        r2[(int)(((double)K - 1.0) + ((double)j + 1.0)) - 1] =
            (log(fmax(b_copula_pmf_eta(y, r1, alpha0, b_lam, type, K),
                      1.0E-16)) -
             log(fmax(b_copula_pmf_eta(y, xb, alpha0, b_lam, type, K),
                      1.0E-16))) /
            0.0002;
      }
    } else {
      i = d_eta->size[0];
      d_eta->size[0] = c_loop_ub;
      emxEnsureCapacity_real_T(d_eta, i);
      xb_data = d_eta->data;
      for (j = 0; j < c_loop_ub; j++) {
        bit = xb0->size[0];
        i = beta->size[0];
        beta->size[0] = xb0->size[0];
        emxEnsureCapacity_real_T(beta, i);
        beta_data = beta->data;
        i = W_current->size[0];
        W_current->size[0] = xb0->size[0];
        emxEnsureCapacity_real_T(W_current, i);
        W_current_data = W_current->data;
        for (i = 0; i < bit; i++) {
          beta_data[i] = y_data[i];
          W_current_data[i] = y_data[i];
        }
        beta_data[j] = y_data[j] + 0.0001;
        W_current_data[j] = y_data[j] - 0.0001;
        xb_data[j] =
            (log(fmax(b_copula_pmf_eta(y, beta, alpha0, b_lam, type, K),
                      1.0E-16)) -
             log(fmax(b_copula_pmf_eta(y, W_current, alpha0, b_lam, type, K),
                      1.0E-16))) /
            0.0002;
      }
      num = ((double)K - 1.0) + q;
      if (((double)K - 1.0) + 1.0 > num) {
        i = 0;
        i5 = 0;
      } else {
        i = (int)(((double)K - 1.0) + 1.0) - 1;
        i5 = (int)num;
      }
      bit = Xwp->size[1] - 1;
      j = beta->size[0];
      beta->size[0] = Xwp->size[1];
      emxEnsureCapacity_real_T(beta, j);
      beta_data = beta->data;
      for (c_i = 0; c_i <= bit; c_i++) {
        beta_data[c_i] = 0.0;
      }
      for (j = 0; j < c_loop_ub; j++) {
        for (c_i = 0; c_i <= bit; c_i++) {
          beta_data[c_i] += Xwp_data[c_i * Xwp->size[0] + j] * xb_data[j];
        }
      }
      bit = i5 - i;
      for (i5 = 0; i5 < bit; i5++) {
        r2[i + i5] = beta_data[i5];
      }
    }
    if ((lambda_fixed_size[0] == 0) || (lambda_fixed_size[1] == 0)) {
      num = theta_data[theta->size[0] - 1];
      r2[theta->size[0] - 1] =
          (log(fmax(b_copula_pmf_eta(y, xb0, alpha0, num + 0.0001, type, K),
                    1.0E-16)) -
           log(fmax(b_copula_pmf_eta(y, xb0, alpha0, num - 0.0001, type, K),
                    1.0E-16))) /
          0.0002;
    }
    for (i = 0; i < loop_ub; i++) {
      Scores_data[i + Scores->size[0] * b_i] = r2[i];
    }
  }
  emxFree_real_T(&r1);
  emxFree_real_T(&W_current);
  emxFree_real_T(&xb);
  emxFree_real_T(&beta);
  emxFree_real_T(&d_eta);
  emxFree_real_T(&xb0);
  emxFree_real_T(&alpha0);
  emxFree_real_T(&r);
  emxFree_real_T(&y);
  for (i = 0; i < b_loop_ub; i++) {
    num = PrY_data[i];
    PrY_data[i] = fmax(num, 2.2204460492503131E-16);
  }
  num = blockedSummation(PrY, PrY->size[0]);
  for (i = 0; i < b_loop_ub; i++) {
    PrY_data[i] /= num;
  }
  for (b_i = 0; b_i < b_loop_ub; b_i++) {
    bit = Scores->size[0];
    if ((b_I->size[0] == Scores->size[0]) &&
        (Scores->size[0] == b_I->size[1])) {
      i = allY->size[0] * allY->size[1];
      allY->size[0] = Scores->size[0];
      allY->size[1] = Scores->size[0];
      emxEnsureCapacity_real_T(allY, i);
      allY_data = allY->data;
      for (i = 0; i < bit; i++) {
        for (i1 = 0; i1 < bit; i1++) {
          allY_data[i1 + allY->size[0] * i] =
              Scores_data[i1 + Scores->size[0] * b_i] *
              Scores_data[i + Scores->size[0] * b_i];
        }
      }
      loop_ub = b_I->size[0] * b_I->size[1];
      for (i = 0; i < loop_ub; i++) {
        I_data[i] += PrY_data[b_i] * allY_data[i];
      }
    } else {
      binary_expand_op_10(b_I, PrY, b_i, Scores);
      I_data = b_I->data;
    }
  }
  emxFree_real_T(&Scores);
  emxFree_real_T(&PrY);
  emxFree_real_T(&allY);
  /*  Weight the per-block pairwise accumulation by 1/(n_sub-1), the */
  /*  standard composite-likelihood weighting for unequal cluster sizes */
  /*  (Varin, Reid & Firth 2011). Design-independent constant for balanced */
  /*  blocks, so design selection is unchanged. */
  if (Xwp->size[0] > 1) {
    loop_ub = b_I->size[0] * b_I->size[1];
    for (i = 0; i < loop_ub; i++) {
      I_data[i] /= (double)Xwp->size[0] - 1.0;
    }
  }
}

/*
 * Arguments    : const emxArray_real_T *idx_wp
 *                const emxArray_real_T *idx_sp_full
 *                double m
 *                const emxArray_real_T *n
 *                double N
 *                const emxArray_real_T *wp_combos
 *                const emxArray_real_T *sp_combos
 *                double w
 *                double s
 * Return Type  : double
 */
static double calculate_penalty(const emxArray_real_T *idx_wp,
                                const emxArray_real_T *idx_sp_full, double m,
                                const emxArray_real_T *n, double N,
                                const emxArray_real_T *wp_combos,
                                const emxArray_real_T *sp_combos, double w,
                                double s)
{
  emxArray_real_T *fac_vals;
  emxArray_real_T *fac_wp;
  emxArray_real_T *full_factor_X;
  const double *idx_sp_full_data;
  const double *idx_wp_data;
  const double *n_data;
  const double *sp_combos_data;
  const double *wp_combos_data;
  double curr_start;
  double penalty;
  double row;
  double *fac_vals_data;
  double *fac_wp_data;
  double *full_factor_X_data;
  int ff;
  int i;
  int i1;
  int i2;
  int i3;
  int loop_ub;
  int loop_ub_tmp;
  int sub;
  int wp;
  sp_combos_data = sp_combos->data;
  wp_combos_data = wp_combos->data;
  n_data = n->data;
  idx_sp_full_data = idx_sp_full->data;
  idx_wp_data = idx_wp->data;
  /*  =================================================================== */
  /*  SHARED PENALTY LOGIC */
  /*  =================================================================== */
  penalty = 0.0;
  emxInit_real_T(&full_factor_X, 2);
  loop_ub_tmp = (int)N;
  i = full_factor_X->size[0] * full_factor_X->size[1];
  full_factor_X->size[0] = (int)N;
  i1 = (int)(w + s);
  full_factor_X->size[1] = i1;
  emxEnsureCapacity_real_T(full_factor_X, i);
  full_factor_X_data = full_factor_X->data;
  loop_ub = (int)N * i1;
  for (i = 0; i < loop_ub; i++) {
    full_factor_X_data[i] = 0.0;
  }
  curr_start = 1.0;
  i = (int)m;
  for (wp = 0; wp < i; wp++) {
    i2 = (int)n_data[wp];
    for (sub = 0; sub < i2; sub++) {
      row = (curr_start + ((double)sub + 1.0)) - 1.0;
      if (w < 1.0) {
        loop_ub = 0;
      } else {
        loop_ub = (int)w;
      }
      for (ff = 0; ff < loop_ub; ff++) {
        full_factor_X_data[((int)row + full_factor_X->size[0] * ff) - 1] =
            wp_combos_data[((int)idx_wp_data[wp] + wp_combos->size[0] * ff) -
                           1];
      }
      if (w + 1.0 > full_factor_X->size[1]) {
        ff = 0;
        i3 = 0;
      } else {
        ff = (int)(w + 1.0) - 1;
        i3 = i1;
      }
      loop_ub = i3 - ff;
      for (i3 = 0; i3 < loop_ub; i3++) {
        full_factor_X_data[((int)row + full_factor_X->size[0] * (ff + i3)) -
                           1] =
            sp_combos_data[((int)idx_sp_full_data[(int)row - 1] +
                            sp_combos->size[0] * i3) -
                           1];
      }
    }
    curr_start += n_data[wp];
  }
  i1 = (int)w;
  emxInit_real_T(&fac_vals, 1);
  emxInit_real_T(&fac_wp, 1);
  for (ff = 0; ff < i1; ff++) {
    i2 = fac_vals->size[0];
    fac_vals->size[0] = (int)N;
    emxEnsureCapacity_real_T(fac_vals, i2);
    fac_vals_data = fac_vals->data;
    for (loop_ub = 0; loop_ub < loop_ub_tmp; loop_ub++) {
      fac_vals_data[loop_ub] =
          full_factor_X_data[loop_ub + full_factor_X->size[0] * ff];
    }
    row = var(fac_vals);
    if (row < 0.0) {
      penalty += 0.0 * (1.0 / (row + 2.2204460492503131E-16));
    }
    if (fac_vals->size[0] != 0) {
      i2 = fac_wp->size[0];
      fac_wp->size[0] = (int)N;
      emxEnsureCapacity_real_T(fac_wp, i2);
      fac_wp_data = fac_wp->data;
      for (i2 = 0; i2 < loop_ub_tmp; i2++) {
        fac_wp_data[i2] = fac_vals_data[i2];
      }
      sort(fac_wp);
    }
  }
  i1 = (int)s;
  for (ff = 0; ff < i1; ff++) {
    double fcol;
    fcol = w + ((double)ff + 1.0);
    i2 = fac_vals->size[0];
    fac_vals->size[0] = (int)N;
    emxEnsureCapacity_real_T(fac_vals, i2);
    fac_vals_data = fac_vals->data;
    for (loop_ub = 0; loop_ub < loop_ub_tmp; loop_ub++) {
      fac_vals_data[loop_ub] =
          full_factor_X_data[loop_ub +
                             full_factor_X->size[0] * ((int)fcol - 1)];
    }
    row = var(fac_vals);
    if (row < 0.0) {
      penalty += 0.0 * (1.0 / (row + 2.2204460492503131E-16));
    }
    curr_start = 1.0;
    for (wp = 0; wp < i; wp++) {
      loop_ub = (int)n_data[wp];
      i2 = fac_wp->size[0];
      fac_wp->size[0] = (int)n_data[wp];
      emxEnsureCapacity_real_T(fac_wp, i2);
      fac_wp_data = fac_wp->data;
      for (i2 = 0; i2 < loop_ub; i2++) {
        fac_wp_data[i2] = 0.0;
      }
      for (sub = 0; sub < loop_ub; sub++) {
        fac_wp_data[sub] =
            full_factor_X_data[((int)((curr_start + ((double)sub + 1.0)) -
                                      1.0) +
                                full_factor_X->size[0] * ((int)fcol - 1)) -
                               1];
      }
      if (fac_wp->size[0] != 0) {
        sort(fac_wp);
      }
      curr_start += n_data[wp];
    }
  }
  emxFree_real_T(&fac_wp);
  emxFree_real_T(&fac_vals);
  emxFree_real_T(&full_factor_X);
  return penalty;
}

/*
 * Arguments    : const double idx_data[]
 *                double m
 *                const emxArray_real_T *n
 *                double N
 *                const emxArray_real_T *weights
 *                double p
 *                const char crit_mode_data[]
 *                const int crit_mode_size[2]
 *                const emxArray_real_T *wp_combos
 *                const emxArray_real_T *sp_combos
 *                const emxArray_real_T *thetaGrid
 *                int K_int
 *                double q
 *                const double sigma2_fixed_data[]
 *                const int sigma2_fixed_size[2]
 *                const double lambda_fixed_data[]
 *                const int lambda_fixed_size[2]
 *                double copulaType
 *                bool is_glmm_approx
 *                bool is_glmm_exact
 *                bool is_copula_pcl
 *                bool is_copula_pcl_godambe
 *                bool is_indep_glm
 *                const emxArray_cell_wrap_0 *modelTerms
 * Return Type  : double
 */
static double computeCriterion_otf(
    const double idx_data[], double m, const emxArray_real_T *n, double N,
    const emxArray_real_T *weights, double p, const char crit_mode_data[],
    const int crit_mode_size[2], const emxArray_real_T *wp_combos,
    const emxArray_real_T *sp_combos, const emxArray_real_T *thetaGrid,
    int K_int, double q, const double sigma2_fixed_data[],
    const int sigma2_fixed_size[2], const double lambda_fixed_data[],
    const int lambda_fixed_size[2], double copulaType, bool is_glmm_approx,
    bool is_glmm_exact, bool is_copula_pcl, bool is_copula_pcl_godambe,
    bool is_indep_glm, const emxArray_cell_wrap_0 *modelTerms)
{
  static const char b_cv[7] = {'a', 'v', 'e', 'r', 'a', 'g', 'e'};
  emxArray_boolean_T *x;
  emxArray_real_T *H_wp;
  emxArray_real_T *I_cond;
  emxArray_real_T *I_total;
  emxArray_real_T *I_wp;
  emxArray_real_T *X_all;
  emxArray_real_T *Xwp;
  emxArray_real_T *alpha;
  emxArray_real_T *b_Xwp;
  emxArray_real_T *idx_sp_full;
  emxArray_real_T *idx_wp;
  emxArray_real_T *logDets;
  emxArray_real_T *r;
  const double *n_data;
  const double *sp_combos_data;
  const double *thetaGrid_data;
  const double *weights_data;
  const double *wp_combos_data;
  double curr_start;
  double penalty;
  double sp_val_idx;
  double *I_total_data;
  double *I_wp_data;
  double *X_all_data;
  double *Xwp_data;
  double *alpha_data;
  double *idx_sp_full_data;
  double *idx_wp_data;
  double *logDets_data;
  int sp_combos_size[2];
  int wp_combos_size[2];
  int b_i;
  int b_loop_ub;
  int b_loop_ub_tmp;
  int i;
  int i1;
  int i2;
  int i3;
  int idx;
  int kk;
  int loop_ub;
  int loop_ub_tmp;
  int sub;
  int t;
  int wp;
  bool b_bool;
  bool exitg1;
  bool *x_data;
  thetaGrid_data = thetaGrid->data;
  sp_combos_data = sp_combos->data;
  wp_combos_data = wp_combos->data;
  weights_data = weights->data;
  n_data = n->data;
  /*  =================================================================== */
  /*  ON-THE-FLY ENGINE FUNCTIONS (MULTI-THREADED MATH) */
  /*  =================================================================== */
  i = (int)m;
  emxInit_real_T(&idx_wp, 1);
  i1 = idx_wp->size[0];
  idx_wp->size[0] = (int)m;
  emxEnsureCapacity_real_T(idx_wp, i1);
  idx_wp_data = idx_wp->data;
  for (b_i = 0; b_i < i; b_i++) {
    idx_wp_data[b_i] = fmin(idx_data[b_i], wp_combos->size[0]);
  }
  i1 = (int)N;
  emxInit_real_T(&idx_sp_full, 1);
  i2 = idx_sp_full->size[0];
  idx_sp_full->size[0] = (int)N;
  emxEnsureCapacity_real_T(idx_sp_full, i2);
  idx_sp_full_data = idx_sp_full->data;
  for (b_i = 0; b_i < i1; b_i++) {
    idx_sp_full_data[b_i] =
        fmin(idx_data[(int)(m + ((double)b_i + 1.0)) - 1], sp_combos->size[0]);
  }
  penalty =
      calculate_penalty(idx_wp, idx_sp_full, m, n, N, wp_combos, sp_combos,
                        wp_combos->size[1], sp_combos->size[1]);
  /*  Pre-extract entire active design matrix to static 2D array */
  emxInit_real_T(&X_all, 2);
  i1 = X_all->size[0] * X_all->size[1];
  X_all->size[0] = (int)N;
  loop_ub_tmp = (int)q;
  X_all->size[1] = (int)q;
  emxEnsureCapacity_real_T(X_all, i1);
  X_all_data = X_all->data;
  loop_ub = (int)N * (int)q;
  for (i1 = 0; i1 < loop_ub; i1++) {
    X_all_data[i1] = 0.0;
  }
  curr_start = 1.0;
  emxInit_real_T(&alpha, 2);
  for (wp = 0; wp < i; wp++) {
    i1 = (int)n_data[wp];
    if (i1 - 1 >= 0) {
      wp_combos_size[0] = 1;
      sp_combos_size[0] = 1;
    }
    for (sub = 0; sub < i1; sub++) {
      double b_sp_combos_data[20];
      double b_wp_combos_data[20];
      idx = (int)((curr_start + ((double)sub + 1.0)) - 1.0) - 1;
      sp_val_idx = idx_sp_full_data[idx];
      b_loop_ub_tmp = wp_combos->size[1];
      wp_combos_size[1] = wp_combos->size[1];
      for (i2 = 0; i2 < b_loop_ub_tmp; i2++) {
        b_wp_combos_data[i2] =
            wp_combos_data[((int)idx_wp_data[wp] + wp_combos->size[0] * i2) -
                           1];
      }
      b_loop_ub_tmp = sp_combos->size[1];
      sp_combos_size[1] = sp_combos->size[1];
      for (i2 = 0; i2 < b_loop_ub_tmp; i2++) {
        b_sp_combos_data[i2] =
            sp_combos_data[((int)sp_val_idx + sp_combos->size[0] * i2) - 1];
      }
      build_model_row(b_wp_combos_data, wp_combos_size, b_sp_combos_data,
                      sp_combos_size, modelTerms, alpha);
      alpha_data = alpha->data;
      for (i2 = 0; i2 < loop_ub_tmp; i2++) {
        X_all_data[idx + X_all->size[0] * i2] = alpha_data[i2];
      }
    }
    curr_start += n_data[wp];
  }
  loop_ub = thetaGrid->size[0];
  emxInit_real_T(&logDets, 1);
  i = logDets->size[0];
  logDets->size[0] = thetaGrid->size[0];
  emxEnsureCapacity_real_T(logDets, i);
  logDets_data = logDets->data;
  if (thetaGrid->size[0] - 1 >= 0) {
    b_loop_ub = (int)p * (int)p;
    i3 = (int)m;
  }
  emxInit_real_T(&I_total, 2);
  emxInit_real_T(&Xwp, 2);
  emxInit_real_T(&I_wp, 2);
  emxInit_real_T(&H_wp, 2);
  emxInit_real_T(&I_cond, 2);
  emxInit_real_T(&r, 2);
  emxInit_real_T(&b_Xwp, 2);
  for (t = 0; t < loop_ub; t++) {
    i = I_total->size[0] * I_total->size[1];
    I_total->size[0] = (int)p;
    I_total->size[1] = (int)p;
    emxEnsureCapacity_real_T(I_total, i);
    I_total_data = I_total->data;
    for (i = 0; i < b_loop_ub; i++) {
      I_total_data[i] = 0.0;
    }
    curr_start = 1.0;
    for (wp = 0; wp < i3; wp++) {
      double d;
      /*  DYNAMIC ALLOCATION: Prevents Coder variable-size slicing error */
      d = n_data[wp];
      i = (int)n_data[wp];
      i1 = Xwp->size[0] * Xwp->size[1];
      Xwp->size[0] = (int)d;
      Xwp->size[1] = (int)q;
      emxEnsureCapacity_real_T(Xwp, i1);
      Xwp_data = Xwp->data;
      sub = (int)d * (int)q;
      for (i1 = 0; i1 < sub; i1++) {
        Xwp_data[i1] = 0.0;
      }
      for (b_loop_ub_tmp = 0; b_loop_ub_tmp < i; b_loop_ub_tmp++) {
        double tmp_data[100];
        idx = (int)((curr_start + ((double)b_loop_ub_tmp + 1.0)) - 1.0);
        for (i1 = 0; i1 < loop_ub_tmp; i1++) {
          tmp_data[i1] = X_all_data[(idx + X_all->size[0] * i1) - 1];
        }
        for (i1 = 0; i1 < loop_ub_tmp; i1++) {
          Xwp_data[b_loop_ub_tmp + Xwp->size[0] * i1] = tmp_data[i1];
        }
      }
      if (is_glmm_approx) {
        b_loop_ub_tmp = thetaGrid->size[1];
        i1 = idx_wp->size[0];
        idx_wp->size[0] = thetaGrid->size[1];
        emxEnsureCapacity_real_T(idx_wp, i1);
        idx_wp_data = idx_wp->data;
        for (i1 = 0; i1 < b_loop_ub_tmp; i1++) {
          idx_wp_data[i1] = thetaGrid_data[t + thetaGrid->size[0] * i1];
        }
        /*  ===================================================================
         */
        /*  1. GLMM APPROXIMATION FISHER */
        /*  ===================================================================
         */
        if ((double)K_int - 1.0 < 1.0) {
          sub = 0;
        } else {
          sub = K_int - 1;
        }
        i1 = alpha->size[0] * alpha->size[1];
        alpha->size[0] = 1;
        alpha->size[1] = sub;
        emxEnsureCapacity_real_T(alpha, i1);
        alpha_data = alpha->data;
        for (i1 = 0; i1 < sub; i1++) {
          alpha_data[i1] = idx_wp_data[i1];
        }
        if (((double)K_int - 1.0) + 1.0 > ((double)K_int - 1.0) + q) {
          i1 = 1;
        } else {
          i1 = (int)(((double)K_int - 1.0) + 1.0);
        }
        if (sigma2_fixed_data[0] <= 1.0E-8) {
          i = I_wp->size[0] * I_wp->size[1];
          I_wp->size[0] = thetaGrid->size[1];
          I_wp->size[1] = thetaGrid->size[1];
          emxEnsureCapacity_real_T(I_wp, i);
          I_wp_data = I_wp->data;
          sub = idx_wp->size[0] * idx_wp->size[0];
          for (i = 0; i < sub; i++) {
            I_wp_data[i] = 0.0;
          }
        } else {
          i2 = I_wp->size[0] * I_wp->size[1];
          I_wp->size[0] = thetaGrid->size[1];
          I_wp->size[1] = thetaGrid->size[1];
          emxEnsureCapacity_real_T(I_wp, i2);
          I_wp_data = I_wp->data;
          idx = idx_wp->size[0] * idx_wp->size[0];
          for (i2 = 0; i2 < idx; i2++) {
            I_wp_data[i2] = 0.0;
          }
          for (kk = 0; kk < 16; kk++) {
            double delta;
            delta = sqrt(2.0 * sigma2_fixed_data[0]) * dv[kk];
            i2 = I_cond->size[0] * I_cond->size[1];
            I_cond->size[0] = b_loop_ub_tmp;
            I_cond->size[1] = b_loop_ub_tmp;
            emxEnsureCapacity_real_T(I_cond, i2);
            alpha_data = I_cond->data;
            for (i2 = 0; i2 < idx; i2++) {
              alpha_data[i2] = 0.0;
            }
            for (b_i = 0; b_i < i; b_i++) {
              sp_val_idx = 0.0;
              i2 = b_Xwp->size[0] * b_Xwp->size[1];
              b_Xwp->size[0] = 1;
              b_Xwp->size[1] = (int)q;
              emxEnsureCapacity_real_T(b_Xwp, i2);
              idx_sp_full_data = b_Xwp->data;
              for (i2 = 0; i2 < loop_ub_tmp; i2++) {
                d = Xwp_data[b_i + Xwp->size[0] * i2];
                sp_val_idx += d * idx_wp_data[(i1 + i2) - 1];
                idx_sp_full_data[i2] = d;
              }
              univariateOrdinalFisher(sp_val_idx + delta, alpha, K_int, b_Xwp,
                                      r);
              idx_sp_full_data = r->data;
              if ((I_cond->size[0] == r->size[0]) &&
                  (I_cond->size[1] == r->size[1])) {
                sub = I_cond->size[0] * I_cond->size[1];
                for (i2 = 0; i2 < sub; i2++) {
                  alpha_data[i2] += idx_sp_full_data[i2];
                }
              } else {
                plus(I_cond, r);
                alpha_data = I_cond->data;
              }
            }
            if ((I_wp->size[0] == I_cond->size[0]) &&
                (I_wp->size[1] == I_cond->size[1])) {
              sub = I_wp->size[0] * I_wp->size[1];
              for (i2 = 0; i2 < sub; i2++) {
                I_wp_data[i2] += dv1[kk] * alpha_data[i2];
              }
            } else {
              binary_expand_op_6(I_wp, dv1[kk], I_cond);
              I_wp_data = I_wp->data;
            }
          }
        }
      } else if (is_glmm_exact) {
        b_loop_ub_tmp = thetaGrid->size[1];
        i = idx_wp->size[0];
        idx_wp->size[0] = thetaGrid->size[1];
        emxEnsureCapacity_real_T(idx_wp, i);
        idx_wp_data = idx_wp->data;
        for (i = 0; i < b_loop_ub_tmp; i++) {
          idx_wp_data[i] = thetaGrid_data[t + thetaGrid->size[0] * i];
        }
        computeFisher_GLMM_Exact(idx_wp, Xwp, K_int, q, sigma2_fixed_data,
                                 sigma2_fixed_size, I_wp);
        I_wp_data = I_wp->data;
      } else if (is_indep_glm) {
        b_loop_ub_tmp = thetaGrid->size[1];
        i1 = idx_wp->size[0];
        idx_wp->size[0] = thetaGrid->size[1];
        emxEnsureCapacity_real_T(idx_wp, i1);
        idx_wp_data = idx_wp->data;
        for (i1 = 0; i1 < b_loop_ub_tmp; i1++) {
          idx_wp_data[i1] = thetaGrid_data[t + thetaGrid->size[0] * i1];
        }
        /*  Treats each sub-plot within the block as an independent observation.
         */
        /*  This yields the cumulative-logit Fisher information ignoring the */
        /*  whole-plot random effect. Used as a diagnostic baseline to test */
        /*  whether dependence modeling materially affects design selection */
        /*  in the operating regime of the prior. */
        /*  ===================================================================
         */
        /*  0. INDEPENDENCE GLM FISHER (no random effect, no copula) */
        /*  ===================================================================
         */
        if ((double)K_int - 1.0 < 1.0) {
          sub = 0;
        } else {
          sub = K_int - 1;
        }
        i1 = alpha->size[0] * alpha->size[1];
        alpha->size[0] = 1;
        alpha->size[1] = sub;
        emxEnsureCapacity_real_T(alpha, i1);
        alpha_data = alpha->data;
        for (i1 = 0; i1 < sub; i1++) {
          alpha_data[i1] = idx_wp_data[i1];
        }
        if (((double)K_int - 1.0) + 1.0 > ((double)K_int - 1.0) + q) {
          i1 = 1;
        } else {
          i1 = (int)(((double)K_int - 1.0) + 1.0);
        }
        i2 = I_wp->size[0] * I_wp->size[1];
        I_wp->size[0] = thetaGrid->size[1];
        I_wp->size[1] = thetaGrid->size[1];
        emxEnsureCapacity_real_T(I_wp, i2);
        I_wp_data = I_wp->data;
        sub = idx_wp->size[0] * idx_wp->size[0];
        for (i2 = 0; i2 < sub; i2++) {
          I_wp_data[i2] = 0.0;
        }
        for (b_i = 0; b_i < i; b_i++) {
          sp_val_idx = 0.0;
          i2 = b_Xwp->size[0] * b_Xwp->size[1];
          b_Xwp->size[0] = 1;
          b_Xwp->size[1] = (int)q;
          emxEnsureCapacity_real_T(b_Xwp, i2);
          idx_sp_full_data = b_Xwp->data;
          for (i2 = 0; i2 < loop_ub_tmp; i2++) {
            d = Xwp_data[b_i + Xwp->size[0] * i2];
            sp_val_idx += d * idx_wp_data[(i1 + i2) - 1];
            idx_sp_full_data[i2] = d;
          }
          univariateOrdinalFisher(sp_val_idx, alpha, K_int, b_Xwp, r);
          idx_sp_full_data = r->data;
          if ((I_wp->size[0] == r->size[0]) && (I_wp->size[1] == r->size[1])) {
            sub = I_wp->size[0] * I_wp->size[1];
            for (i2 = 0; i2 < sub; i2++) {
              I_wp_data[i2] += idx_sp_full_data[i2];
            }
          } else {
            plus(I_wp, r);
            I_wp_data = I_wp->data;
          }
        }
      } else if (is_copula_pcl_godambe) {
        /*  PCL with Godambe information G = H J^{-1} H, evaluated per block. */
        /*  Computes J (variability) and H (sensitivity) via the existing */
        /*  PCL accumulator and combines them in matrix form. */
        b_loop_ub_tmp = thetaGrid->size[1];
        i = idx_wp->size[0];
        idx_wp->size[0] = thetaGrid->size[1];
        emxEnsureCapacity_real_T(idx_wp, i);
        idx_wp_data = idx_wp->data;
        for (i = 0; i < b_loop_ub_tmp; i++) {
          idx_wp_data[i] = thetaGrid_data[t + thetaGrid->size[0] * i];
        }
        computeFisher_Copula(idx_wp, Xwp, K_int, q, copulaType,
                             lambda_fixed_data, lambda_fixed_size, I_wp);
        I_wp_data = I_wp->data;
        i = idx_wp->size[0];
        idx_wp->size[0] = thetaGrid->size[1];
        emxEnsureCapacity_real_T(idx_wp, i);
        idx_wp_data = idx_wp->data;
        for (i = 0; i < b_loop_ub_tmp; i++) {
          idx_wp_data[i] = thetaGrid_data[t + thetaGrid->size[0] * i];
        }
        b_computeFisher_Copula(idx_wp, Xwp, K_int, q, copulaType,
                               lambda_fixed_data, lambda_fixed_size, H_wp);
        /*  Combine sensitivity matrix H and variability matrix J into the */
        /*  Godambe information G = H J^{-1} H. Uses ridge stabilization on J */
        /*  to ensure numerical invertibility. */
        /*  ===================================================================
         */
        /*  3. COPULA FISHER (EXACT & PCL) */
        /*  ===================================================================
         */
        /*  GODAMBE COMBINATION: G = H J^{-1} H */
        /*  ===================================================================
         */
        /*  Ridge stabilization: add a tiny multiple of identity scaled to J's
         */
        /*  diagonal magnitude to ensure positive-definite invertibility. */
        if ((I_wp->size[0] == 1) && (I_wp->size[1] == 1)) {
          i = idx_wp->size[0];
          idx_wp->size[0] = 1;
          emxEnsureCapacity_real_T(idx_wp, i);
          idx_wp_data = idx_wp->data;
          idx_wp_data[0] = I_wp_data[0];
        } else {
          sub = I_wp->size[0];
          idx = I_wp->size[1];
          if (sub <= idx) {
            idx = sub;
          }
          if (I_wp->size[1] <= 0) {
            idx = 0;
          }
          i = idx_wp->size[0];
          idx_wp->size[0] = idx;
          emxEnsureCapacity_real_T(idx_wp, i);
          idx_wp_data = idx_wp->data;
          i = idx - 1;
          for (b_i = 0; b_i <= i; b_i++) {
            idx_wp_data[b_i] = I_wp_data[b_i + I_wp->size[0] * b_i];
          }
        }
        sub = idx_wp->size[0];
        i = idx_sp_full->size[0];
        idx_sp_full->size[0] = idx_wp->size[0];
        emxEnsureCapacity_real_T(idx_sp_full, i);
        idx_sp_full_data = idx_sp_full->data;
        for (b_i = 0; b_i < sub; b_i++) {
          idx_sp_full_data[b_i] = fabs(idx_wp_data[b_i]);
        }
        if (idx_sp_full->size[0] <= 2) {
          if (idx_sp_full->size[0] == 1) {
            sp_val_idx = idx_sp_full_data[0];
          } else {
            sp_val_idx = idx_sp_full_data[idx_sp_full->size[0] - 1];
            if ((!(idx_sp_full_data[0] < sp_val_idx)) &&
                ((!rtIsNaN(idx_sp_full_data[0])) || rtIsNaN(sp_val_idx))) {
              sp_val_idx = idx_sp_full_data[0];
            }
          }
        } else {
          if (!rtIsNaN(idx_sp_full_data[0])) {
            idx = 1;
          } else {
            idx = 0;
            b_i = 2;
            exitg1 = false;
            while ((!exitg1) && (b_i <= sub)) {
              if (!rtIsNaN(idx_sp_full_data[b_i - 1])) {
                idx = b_i;
                exitg1 = true;
              } else {
                b_i++;
              }
            }
          }
          if (idx == 0) {
            sp_val_idx = idx_sp_full_data[0];
          } else {
            sp_val_idx = idx_sp_full_data[idx - 1];
            i = idx + 1;
            for (b_i = i; b_i <= sub; b_i++) {
              d = idx_sp_full_data[b_i - 1];
              if (sp_val_idx < d) {
                sp_val_idx = d;
              }
            }
          }
        }
        sp_val_idx = 1.0E-10 * sp_val_idx + 1.0E-12;
        idx = I_wp->size[0];
        i = I_cond->size[0] * I_cond->size[1];
        I_cond->size[0] = I_wp->size[0];
        I_cond->size[1] = I_wp->size[0];
        emxEnsureCapacity_real_T(I_cond, i);
        alpha_data = I_cond->data;
        sub = I_wp->size[0] * I_wp->size[0];
        for (i = 0; i < sub; i++) {
          alpha_data[i] = 0.0;
        }
        if (I_wp->size[0] > 0) {
          for (b_i = 0; b_i < idx; b_i++) {
            alpha_data[b_i + I_cond->size[0] * b_i] = 1.0;
          }
        }
        if ((I_wp->size[0] == I_cond->size[0]) &&
            (I_wp->size[1] == I_cond->size[1])) {
          i = Xwp->size[0] * Xwp->size[1];
          Xwp->size[0] = I_wp->size[0];
          Xwp->size[1] = I_wp->size[1];
          emxEnsureCapacity_real_T(Xwp, i);
          Xwp_data = Xwp->data;
          sub = I_wp->size[0] * I_wp->size[1];
          for (i = 0; i < sub; i++) {
            Xwp_data[i] = I_wp_data[i] + sp_val_idx * alpha_data[i];
          }
          mldivide(Xwp, H_wp, r);
        } else {
          binary_expand_op_8(r, I_wp, sp_val_idx, I_cond, H_wp);
        }
        mtimes(H_wp, r, I_wp);
        I_wp_data = I_wp->data;
        /*  Symmetrize to remove tiny floating-point asymmetries. */
        if (I_wp->size[0] == I_wp->size[1]) {
          sub = I_wp->size[0];
          i = Xwp->size[0] * Xwp->size[1];
          Xwp->size[0] = I_wp->size[0];
          idx = I_wp->size[1];
          Xwp->size[1] = I_wp->size[1];
          emxEnsureCapacity_real_T(Xwp, i);
          Xwp_data = Xwp->data;
          for (i = 0; i < idx; i++) {
            for (i1 = 0; i1 < sub; i1++) {
              Xwp_data[i1 + Xwp->size[0] * i] =
                  0.5 * (I_wp_data[i1 + I_wp->size[0] * i] +
                         I_wp_data[i + I_wp->size[0] * i1]);
            }
          }
          i = I_wp->size[0] * I_wp->size[1];
          I_wp->size[0] = sub;
          I_wp->size[1] = idx;
          emxEnsureCapacity_real_T(I_wp, i);
          I_wp_data = I_wp->data;
          sub = Xwp->size[0] * Xwp->size[1];
          for (i = 0; i < sub; i++) {
            I_wp_data[i] = Xwp_data[i];
          }
        } else {
          binary_expand_op_7(I_wp);
          I_wp_data = I_wp->data;
        }
      } else if (is_copula_pcl) {
        b_loop_ub_tmp = thetaGrid->size[1];
        i = idx_wp->size[0];
        idx_wp->size[0] = thetaGrid->size[1];
        emxEnsureCapacity_real_T(idx_wp, i);
        idx_wp_data = idx_wp->data;
        for (i = 0; i < b_loop_ub_tmp; i++) {
          idx_wp_data[i] = thetaGrid_data[t + thetaGrid->size[0] * i];
        }
        computeFisher_Copula(idx_wp, Xwp, K_int, q, copulaType,
                             lambda_fixed_data, lambda_fixed_size, I_wp);
        I_wp_data = I_wp->data;
      } else {
        b_loop_ub_tmp = thetaGrid->size[1];
        i = idx_wp->size[0];
        idx_wp->size[0] = thetaGrid->size[1];
        emxEnsureCapacity_real_T(idx_wp, i);
        idx_wp_data = idx_wp->data;
        for (i = 0; i < b_loop_ub_tmp; i++) {
          idx_wp_data[i] = thetaGrid_data[t + thetaGrid->size[0] * i];
        }
        c_computeFisher_Copula(idx_wp, Xwp, K_int, q, copulaType,
                               lambda_fixed_data, lambda_fixed_size, I_wp);
        I_wp_data = I_wp->data;
      }
      if ((I_total->size[0] == I_wp->size[0]) &&
          (I_total->size[1] == I_wp->size[1])) {
        sub = I_total->size[0] * I_total->size[1];
        for (i = 0; i < sub; i++) {
          I_total_data[i] += I_wp_data[i];
        }
      } else {
        plus(I_total, I_wp);
        I_total_data = I_total->data;
      }
      curr_start += n_data[wp];
    }
    /*  =================================================================== */
    /*  UTILITY HELPERS */
    /*  =================================================================== */
    i = I_total->size[0];
    for (b_i = 0; b_i < i; b_i++) {
      I_total_data[b_i + I_total->size[0] * b_i] += 0.0001;
    }
    sub = I_total->size[0];
    idx = I_total->size[1];
    if (sub <= idx) {
      idx = sub;
    }
    sub = 0;
    b_loop_ub_tmp = 0;
    if (idx != 0) {
      b_loop_ub_tmp = xpotrf(idx, I_total, I_total->size[0]);
      I_total_data = I_total->data;
      if (b_loop_ub_tmp == 0) {
        sub = idx;
      } else {
        sub = b_loop_ub_tmp - 1;
      }
      for (idx = 0; idx <= sub - 2; idx++) {
        i = idx + 2;
        for (b_i = i; b_i <= sub; b_i++) {
          I_total_data[(b_i + I_total->size[0] * idx) - 1] = 0.0;
        }
      }
    }
    if (sub < 1) {
      sub = 0;
    }
    if (b_loop_ub_tmp == 0) {
      if (sub == 1) {
        i = idx_wp->size[0];
        idx_wp->size[0] = 1;
        emxEnsureCapacity_real_T(idx_wp, i);
        idx_wp_data = idx_wp->data;
        idx_wp_data[0] = I_total_data[0];
      } else {
        if (sub > 0) {
          idx = sub;
        } else {
          idx = 0;
        }
        i = idx_wp->size[0];
        idx_wp->size[0] = idx;
        emxEnsureCapacity_real_T(idx_wp, i);
        idx_wp_data = idx_wp->data;
        i = idx - 1;
        for (b_i = 0; b_i <= i; b_i++) {
          idx_wp_data[b_i] = I_total_data[b_i + I_total->size[0] * b_i];
        }
      }
      b_loop_ub_tmp = idx_wp->size[0];
      for (i = 0; i < b_loop_ub_tmp; i++) {
        sp_val_idx = idx_wp_data[i];
        idx_wp_data[i] = fmax(sp_val_idx, 1.0E-100);
      }
      for (b_i = 0; b_i < b_loop_ub_tmp; b_i++) {
        idx_wp_data[b_i] = log(idx_wp_data[b_i]);
      }
      logDets_data[t] = 2.0 * blockedSummation(idx_wp, idx_wp->size[0]);
    } else {
      logDets_data[t] = -1.0E+20;
    }
  }
  emxFree_real_T(&b_Xwp);
  emxFree_real_T(&r);
  emxFree_real_T(&I_cond);
  emxFree_real_T(&alpha);
  emxFree_real_T(&H_wp);
  emxFree_real_T(&I_wp);
  emxFree_real_T(&Xwp);
  emxFree_real_T(&I_total);
  emxFree_real_T(&X_all);
  emxFree_real_T(&idx_sp_full);
  emxFree_real_T(&idx_wp);
  b_bool = false;
  if (crit_mode_size[1] == 7) {
    idx = 0;
    int exitg2;
    do {
      exitg2 = 0;
      if (idx < 7) {
        if (cv[(unsigned char)crit_mode_data[idx] & 127] !=
            cv[(int)b_cv[idx]]) {
          exitg2 = 1;
        } else {
          idx++;
        }
      } else {
        b_bool = true;
        exitg2 = 1;
      }
    } while (exitg2 == 0);
  }
  if (b_bool) {
    sp_val_idx = 0.0;
    b_loop_ub = weights->size[0];
    for (i = 0; i < b_loop_ub; i++) {
      sp_val_idx += weights_data[i] * logDets_data[i];
    }
  } else {
    sp_val_idx = minimum(logDets);
  }
  /*  Guard: the G-J-S rule has negative vertex weights for p > 7. A node */
  /*  whose information is singular (fast_logdet returns -1e20) times a negative
   */
  /*  weight would score the design +huge, so any failed node rejects the
   * design. */
  /*  Applied only when some weight is negative, so the axial rule is unchanged.
   */
  emxInit_boolean_T(&x);
  b_loop_ub = weights->size[0];
  i = x->size[0];
  x->size[0] = weights->size[0];
  emxEnsureCapacity_boolean_T(x, i);
  x_data = x->data;
  for (i = 0; i < b_loop_ub; i++) {
    x_data[i] = (weights_data[i] < 0.0);
  }
  b_bool = false;
  idx = 1;
  exitg1 = false;
  while ((!exitg1) && (idx <= x->size[0])) {
    if (x_data[idx - 1]) {
      b_bool = true;
      exitg1 = true;
    } else {
      idx++;
    }
  }
  if (b_bool) {
    i = x->size[0];
    x->size[0] = thetaGrid->size[0];
    emxEnsureCapacity_boolean_T(x, i);
    x_data = x->data;
    for (i = 0; i < loop_ub; i++) {
      x_data[i] = (logDets_data[i] <= -1.0E+19);
    }
    b_bool = false;
    idx = 1;
    exitg1 = false;
    while ((!exitg1) && (idx <= x->size[0])) {
      if (x_data[idx - 1]) {
        b_bool = true;
        exitg1 = true;
      } else {
        idx++;
      }
    }
    if (b_bool) {
      sp_val_idx = -1.0E+20;
    }
  }
  emxFree_boolean_T(&x);
  emxFree_real_T(&logDets);
  return sp_val_idx - penalty;
}

/*
 * Arguments    : const emxArray_real_T *theta
 *                const emxArray_real_T *Xwp
 *                int K
 *                double q
 *                double type
 *                const double lambda_fixed_data[]
 *                const int lambda_fixed_size[2]
 *                emxArray_real_T *b_I
 * Return Type  : void
 */
static void computeFisher_Copula(const emxArray_real_T *theta,
                                 const emxArray_real_T *Xwp, int K, double q,
                                 double type, const double lambda_fixed_data[],
                                 const int lambda_fixed_size[2],
                                 emxArray_real_T *b_I)
{
  emxArray_real_T *U;
  emxArray_real_T *X_pair;
  emxArray_real_T *alpha0;
  emxArray_real_T *am;
  emxArray_real_T *ap;
  emxArray_real_T *b_U;
  emxArray_uint32_T *Y_pairs;
  const double *Xwp_data;
  const double *theta_data;
  double lam;
  double n_outcomes_tmp;
  double *I_data;
  double *U_data;
  double *X_pair_data;
  double *alpha0_data;
  double *am_data;
  int aoffset;
  int b_i;
  int b_loop_ub;
  int c_i;
  int c_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int i5;
  int inner;
  int j;
  int k;
  int loop_ub;
  int loop_ub_tmp;
  int r;
  unsigned int row;
  int y2;
  unsigned int *Y_pairs_data;
  Xwp_data = Xwp->data;
  theta_data = theta->data;
  loop_ub = theta->size[0];
  i = b_I->size[0] * b_I->size[1];
  b_I->size[0] = theta->size[0];
  b_I->size[1] = theta->size[0];
  emxEnsureCapacity_real_T(b_I, i);
  I_data = b_I->data;
  loop_ub_tmp = theta->size[0] * theta->size[0];
  for (i = 0; i < loop_ub_tmp; i++) {
    I_data[i] = 0.0;
  }
  n_outcomes_tmp = (double)K * (double)K;
  emxInit_uint32_T(&Y_pairs, 2);
  i = (int)n_outcomes_tmp;
  i1 = Y_pairs->size[0] * Y_pairs->size[1];
  Y_pairs->size[0] = (int)n_outcomes_tmp;
  Y_pairs->size[1] = 2;
  emxEnsureCapacity_uint32_T(Y_pairs, i1);
  Y_pairs_data = Y_pairs->data;
  aoffset = (int)n_outcomes_tmp << 1;
  for (i1 = 0; i1 < aoffset; i1++) {
    Y_pairs_data[i1] = 0U;
  }
  row = 1U;
  for (loop_ub_tmp = 0; loop_ub_tmp < K; loop_ub_tmp++) {
    for (y2 = 0; y2 < K; y2++) {
      aoffset = (int)(row + (unsigned int)y2) - 1;
      Y_pairs_data[aoffset] = (unsigned int)loop_ub_tmp;
      Y_pairs_data[aoffset + Y_pairs->size[0]] = (unsigned int)y2;
    }
    if (K - 1 >= 0) {
      row += (unsigned int)K;
    }
  }
  i1 = Xwp->size[0];
  emxInit_real_T(&X_pair, 2);
  emxInit_real_T(&U, 1);
  emxInit_real_T(&alpha0, 1);
  emxInit_real_T(&ap, 1);
  emxInit_real_T(&am, 1);
  emxInit_real_T(&b_U, 2);
  for (b_i = 0; b_i <= i1 - 2; b_i++) {
    y2 = Xwp->size[0] - b_i;
    for (j = 0; j <= y2 - 2; j++) {
      double xb0_tmp;
      c_i = b_i + j;
      i2 = X_pair->size[0] * X_pair->size[1];
      X_pair->size[0] = 2;
      loop_ub_tmp = Xwp->size[1];
      X_pair->size[1] = Xwp->size[1];
      emxEnsureCapacity_real_T(X_pair, i2);
      X_pair_data = X_pair->data;
      for (i2 = 0; i2 < loop_ub_tmp; i2++) {
        X_pair_data[2 * i2] = Xwp_data[b_i + Xwp->size[0] * i2];
        X_pair_data[2 * i2 + 1] = Xwp_data[(c_i + Xwp->size[0] * i2) + 1];
      }
      if ((int)n_outcomes_tmp - 1 >= 0) {
        b_loop_ub = loop_ub;
        if ((double)K - 1.0 < 1.0) {
          c_loop_ub = 0;
        } else {
          c_loop_ub = K - 1;
        }
        xb0_tmp = ((double)K - 1.0) + q;
        if (((double)K - 1.0) + 1.0 > xb0_tmp) {
          i3 = 0;
          i4 = 0;
        } else {
          i3 = (int)(((double)K - 1.0) + 1.0) - 1;
          i4 = (int)xb0_tmp;
        }
        if ((lambda_fixed_size[0] == 0) || (lambda_fixed_size[1] == 0)) {
          lam = theta_data[theta->size[0] - 1];
        } else {
          lam = lambda_fixed_data[0];
        }
        inner = Xwp->size[1];
      }
      for (k = 0; k < i; k++) {
        double xb0[2];
        double y_pair[2];
        double a;
        y_pair[0] = Y_pairs_data[k];
        y_pair[1] = Y_pairs_data[k + Y_pairs->size[0]];
        a = evaluate_copula_pmf(y_pair, X_pair, theta, K, q, type,
                                lambda_fixed_data, lambda_fixed_size);
        /*  Lemma-1 chain-rule score over min(p, n_sub+K-1) effective
         * coordinates */
        /*  (the n_sub linear predictors of the term -- 2 for a PCL pair -- and
         * the K-1 */
        /*  cutpoints), mapped to theta by the chain rule. Reproduces the
         * all-parameter */
        /*  finite-difference score exactly. */
        i2 = U->size[0];
        U->size[0] = loop_ub;
        emxEnsureCapacity_real_T(U, i2);
        U_data = U->data;
        for (i2 = 0; i2 < b_loop_ub; i2++) {
          U_data[i2] = 0.0;
        }
        i2 = alpha0->size[0];
        alpha0->size[0] = c_loop_ub;
        emxEnsureCapacity_real_T(alpha0, i2);
        alpha0_data = alpha0->data;
        for (i2 = 0; i2 < c_loop_ub; i2++) {
          alpha0_data[i2] = theta_data[i2];
        }
        xb0[0] = 0.0;
        xb0[1] = 0.0;
        for (c_i = 0; c_i < inner; c_i++) {
          aoffset = c_i << 1;
          xb0_tmp = theta_data[i3 + c_i];
          xb0[0] += X_pair_data[aoffset] * xb0_tmp;
          xb0[1] += X_pair_data[aoffset + 1] * xb0_tmp;
        }
        for (c_i = 0; c_i <= K - 2; c_i++) {
          i2 = ap->size[0];
          ap->size[0] = c_loop_ub;
          emxEnsureCapacity_real_T(ap, i2);
          alpha0_data = ap->data;
          i2 = am->size[0];
          am->size[0] = c_loop_ub;
          emxEnsureCapacity_real_T(am, i2);
          am_data = am->data;
          for (i2 = 0; i2 < c_loop_ub; i2++) {
            alpha0_data[i2] = theta_data[i2];
            am_data[i2] = theta_data[i2];
          }
          alpha0_data[c_i] = theta_data[c_i] + 0.0001;
          am_data[c_i] = theta_data[c_i] - 0.0001;
          U_data[c_i] = (log(fmax(copula_pmf_eta(y_pair, xb0, ap, lam, type, K),
                                  1.0E-16)) -
                         log(fmax(copula_pmf_eta(y_pair, xb0, am, lam, type, K),
                                  1.0E-16))) /
                        0.0002;
        }
        if (q <= 2.0) {
          i2 = (int)q;
          for (r = 0; r < i2; r++) {
            double ep[2];
            aoffset = i4 - i3;
            i5 = ap->size[0];
            ap->size[0] = aoffset;
            emxEnsureCapacity_real_T(ap, i5);
            alpha0_data = ap->data;
            for (i5 = 0; i5 < aoffset; i5++) {
              alpha0_data[i5] = theta_data[i3 + i5];
            }
            xb0_tmp = theta_data[i3 + r];
            alpha0_data[r] = xb0_tmp + 0.0001;
            i5 = am->size[0];
            am->size[0] = aoffset;
            emxEnsureCapacity_real_T(am, i5);
            am_data = am->data;
            for (i5 = 0; i5 < aoffset; i5++) {
              am_data[i5] = theta_data[i3 + i5];
            }
            am_data[r] = xb0_tmp - 0.0001;
            ep[0] = 0.0;
            ep[1] = 0.0;
            for (c_i = 0; c_i < loop_ub_tmp; c_i++) {
              aoffset = c_i << 1;
              ep[0] += X_pair_data[aoffset] * alpha0_data[c_i];
              ep[1] += X_pair_data[aoffset + 1] * alpha0_data[c_i];
            }
            xb0_tmp = copula_pmf_eta(y_pair, ep, alpha0, lam, type, K);
            ep[0] = 0.0;
            ep[1] = 0.0;
            for (c_i = 0; c_i < loop_ub_tmp; c_i++) {
              aoffset = c_i << 1;
              ep[0] += X_pair_data[aoffset] * am_data[c_i];
              ep[1] += X_pair_data[aoffset + 1] * am_data[c_i];
            }
            U_data[(int)(((double)K - 1.0) + ((double)r + 1.0)) - 1] =
                (log(fmax(xb0_tmp, 1.0E-16)) -
                 log(fmax(copula_pmf_eta(y_pair, ep, alpha0, lam, type, K),
                          1.0E-16))) /
                0.0002;
          }
        } else {
          double em[2];
          double ep[2];
          double d_eta_idx_0;
          double d_eta_idx_1;
          ep[1] = xb0[1];
          em[1] = xb0[1];
          ep[0] = xb0[0] + 0.0001;
          em[0] = xb0[0] - 0.0001;
          d_eta_idx_0 =
              (log(fmax(copula_pmf_eta(y_pair, ep, alpha0, lam, type, K),
                        1.0E-16)) -
               log(fmax(copula_pmf_eta(y_pair, em, alpha0, lam, type, K),
                        1.0E-16))) /
              0.0002;
          ep[0] = xb0[0];
          em[0] = xb0[0];
          ep[1] = xb0[1] + 0.0001;
          em[1] = xb0[1] - 0.0001;
          d_eta_idx_1 =
              (log(fmax(copula_pmf_eta(y_pair, ep, alpha0, lam, type, K),
                        1.0E-16)) -
               log(fmax(copula_pmf_eta(y_pair, em, alpha0, lam, type, K),
                        1.0E-16))) /
              0.0002;
          xb0_tmp = ((double)K - 1.0) + q;
          if (((double)K - 1.0) + 1.0 > xb0_tmp) {
            i2 = 0;
            i5 = 0;
          } else {
            i2 = (int)(((double)K - 1.0) + 1.0) - 1;
            i5 = (int)xb0_tmp;
          }
          aoffset = ap->size[0];
          ap->size[0] = loop_ub_tmp;
          emxEnsureCapacity_real_T(ap, aoffset);
          alpha0_data = ap->data;
          for (c_i = 0; c_i < loop_ub_tmp; c_i++) {
            aoffset = c_i << 1;
            alpha0_data[c_i] = X_pair_data[aoffset] * d_eta_idx_0 +
                               X_pair_data[aoffset + 1] * d_eta_idx_1;
          }
          aoffset = i5 - i2;
          for (i5 = 0; i5 < aoffset; i5++) {
            U_data[i2 + i5] = alpha0_data[i5];
          }
        }
        if ((lambda_fixed_size[0] == 0) || (lambda_fixed_size[1] == 0)) {
          xb0_tmp = theta_data[theta->size[0] - 1];
          U_data[theta->size[0] - 1] =
              (log(fmax(copula_pmf_eta(y_pair, xb0, alpha0, xb0_tmp + 0.0001,
                                       type, K),
                        1.0E-16)) -
               log(fmax(copula_pmf_eta(y_pair, xb0, alpha0, xb0_tmp - 0.0001,
                                       type, K),
                        1.0E-16))) /
              0.0002;
        }
        if ((b_I->size[0] == U->size[0]) && (U->size[0] == b_I->size[1])) {
          i2 = b_U->size[0] * b_U->size[1];
          b_U->size[0] = loop_ub;
          b_U->size[1] = loop_ub;
          emxEnsureCapacity_real_T(b_U, i2);
          alpha0_data = b_U->data;
          for (i2 = 0; i2 < loop_ub; i2++) {
            for (i5 = 0; i5 < loop_ub; i5++) {
              alpha0_data[i5 + b_U->size[0] * i2] = U_data[i5] * U_data[i2];
            }
          }
          aoffset = b_I->size[0] * b_I->size[1];
          for (i2 = 0; i2 < aoffset; i2++) {
            I_data[i2] += a * alpha0_data[i2];
          }
        } else {
          binary_expand_op_9(b_I, a, U);
          I_data = b_I->data;
        }
      }
    }
  }
  emxFree_real_T(&b_U);
  emxFree_real_T(&am);
  emxFree_real_T(&ap);
  emxFree_real_T(&alpha0);
  emxFree_real_T(&U);
  emxFree_real_T(&X_pair);
  emxFree_uint32_T(&Y_pairs);
  /*  Weight the per-block pairwise accumulation by 1/(n_sub-1), the */
  /*  standard composite-likelihood weighting for unequal cluster sizes */
  /*  (Varin, Reid & Firth 2011). Design-independent constant for balanced */
  /*  blocks, so design selection is unchanged. */
  if (Xwp->size[0] > 1) {
    loop_ub = b_I->size[0] * b_I->size[1];
    for (i = 0; i < loop_ub; i++) {
      I_data[i] /= (double)Xwp->size[0] - 1.0;
    }
  }
}

/*
 * Arguments    : const emxArray_real_T *theta
 *                const emxArray_real_T *Xwp
 *                int K
 *                double q
 *                const double sigma2_fixed_data[]
 *                const int sigma2_fixed_size[2]
 *                emxArray_real_T *b_I
 * Return Type  : void
 */
static void computeFisher_GLMM_Exact(const emxArray_real_T *theta,
                                     const emxArray_real_T *Xwp, int K,
                                     double q, const double sigma2_fixed_data[],
                                     const int sigma2_fixed_size[2],
                                     emxArray_real_T *b_I)
{
  emxArray_real_T *PrY;
  emxArray_real_T *Scores;
  emxArray_real_T *allY;
  emxArray_real_T *alpha0;
  emxArray_real_T *am;
  emxArray_real_T *ap;
  emxArray_real_T *bm;
  emxArray_real_T *d_alpha;
  emxArray_real_T *d_eta;
  emxArray_real_T *em;
  emxArray_real_T *eta;
  emxArray_real_T *eta0;
  emxArray_real_T *r;
  emxArray_real_T *y;
  const double *Xwp_data;
  const double *theta_data;
  double b_s2;
  double d;
  double num;
  double s2;
  double temp;
  double *PrY_data;
  double *Scores_data;
  double *allY_data;
  double *ap_data;
  double *eta0_data;
  double *eta_data;
  double *r1;
  double *y_data;
  int b_i;
  int b_inner;
  int b_loop_ub;
  int b_mc;
  int b_r;
  int c_loop_ub;
  int d_loop_ub;
  int e_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int inner;
  int iy;
  int j;
  int k;
  int loop_ub;
  int loop_ub_tmp;
  int mc;
  int n_tmp;
  bool b;
  Xwp_data = Xwp->data;
  theta_data = theta->data;
  /*  =================================================================== */
  /*  2. GLMM EXACT FISHER */
  /*  =================================================================== */
  d = ((double)K - 1.0) + q;
  if (((double)K - 1.0) + 1.0 > d) {
    i = 0;
  } else {
    i = (int)(((double)K - 1.0) + 1.0) - 1;
  }
  b = ((sigma2_fixed_size[0] == 0) || (sigma2_fixed_size[1] == 0));
  if (b) {
    s2 = theta_data[theta->size[0] - 1];
  } else {
    s2 = sigma2_fixed_data[0];
  }
  n_tmp = Xwp->size[0] - 1;
  num = rt_powd_snf(K, Xwp->size[0]);
  loop_ub = (int)rt_powd_snf(K, Xwp->size[0]);
  emxInit_real_T(&allY, 2);
  i1 = allY->size[0] * allY->size[1];
  allY->size[0] = (int)num;
  b_loop_ub = Xwp->size[0];
  allY->size[1] = Xwp->size[0];
  emxEnsureCapacity_real_T(allY, i1);
  allY_data = allY->data;
  for (b_i = 0; b_i < loop_ub; b_i++) {
    temp = ((double)b_i + 1.0) - 1.0;
    for (j = 0; j <= n_tmp; j++) {
      allY_data[b_i + allY->size[0] * (n_tmp - j)] = b_mod(temp, K);
      temp /= (double)K;
      temp = floor(temp);
    }
  }
  emxInit_real_T(&PrY, 1);
  i1 = PrY->size[0];
  PrY->size[0] = (int)num;
  emxEnsureCapacity_real_T(PrY, i1);
  PrY_data = PrY->data;
  c_loop_ub = theta->size[0];
  emxInit_real_T(&Scores, 2);
  i1 = Scores->size[0] * Scores->size[1];
  Scores->size[0] = theta->size[0];
  Scores->size[1] = (int)num;
  emxEnsureCapacity_real_T(Scores, i1);
  Scores_data = Scores->data;
  if (allY->size[0] - 1 >= 0) {
    d_loop_ub = Xwp->size[0];
    mc = Xwp->size[0] - 1;
    inner = Xwp->size[1];
    e_loop_ub = theta->size[0];
    if ((double)K - 1.0 < 1.0) {
      loop_ub_tmp = 0;
    } else {
      loop_ub_tmp = K - 1;
    }
    if (((double)K - 1.0) + 1.0 > d) {
      i2 = 0;
      i3 = 0;
    } else {
      i2 = (int)(((double)K - 1.0) + 1.0) - 1;
      i3 = (int)d;
    }
    if (b) {
      b_s2 = theta_data[theta->size[0] - 1];
    } else {
      b_s2 = sigma2_fixed_data[0];
    }
    b_mc = Xwp->size[0] - 1;
    b_inner = Xwp->size[1];
  }
  emxInit_real_T(&y, 2);
  emxInit_real_T(&r, 1);
  emxInit_real_T(&eta, 1);
  emxInit_real_T(&alpha0, 2);
  emxInit_real_T(&eta0, 1);
  emxInit_real_T(&d_alpha, 1);
  emxInit_real_T(&ap, 2);
  emxInit_real_T(&am, 2);
  emxInit_real_T(&bm, 1);
  emxInit_real_T(&d_eta, 1);
  emxInit_real_T(&em, 1);
  for (iy = 0; iy < loop_ub; iy++) {
    double pr;
    int aoffset;
    i1 = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = b_loop_ub;
    emxEnsureCapacity_real_T(y, i1);
    y_data = y->data;
    for (i1 = 0; i1 < d_loop_ub; i1++) {
      y_data[i1] = allY_data[iy + allY->size[0] * i1];
    }
    pr = 0.0;
    for (j = 0; j < 16; j++) {
      double delta;
      double pr_cond;
      delta = sqrt(2.0 * s2) * dv[j];
      i1 = eta->size[0];
      eta->size[0] = b_loop_ub;
      emxEnsureCapacity_real_T(eta, i1);
      eta_data = eta->data;
      for (b_i = 0; b_i <= mc; b_i++) {
        eta_data[b_i] = 0.0;
      }
      for (k = 0; k < inner; k++) {
        aoffset = k * Xwp->size[0];
        for (b_i = 0; b_i <= mc; b_i++) {
          eta_data[b_i] += Xwp_data[aoffset + b_i] * theta_data[i + k];
        }
      }
      pr_cond = 1.0;
      for (b_i = 0; b_i < b_loop_ub; b_i++) {
        double p1;
        num = eta_data[b_i] + delta;
        eta_data[b_i] = num;
        temp = y_data[b_i];
        if (temp < 0.0) {
          p1 = 0.0;
        } else if (temp >= (double)K - 1.0) {
          p1 = 1.0;
        } else {
          p1 = 1.0 / (exp(-(theta_data[(int)(temp + 1.0) - 1] + num)) + 1.0);
        }
        if (temp - 1.0 < 0.0) {
          num = 0.0;
        } else if (temp - 1.0 >= (double)K - 1.0) {
          num = 1.0;
        } else {
          num = 1.0 /
                (exp(-(theta_data[(int)((temp - 1.0) + 1.0) - 1] + num)) + 1.0);
        }
        pr_cond *= fmax(p1 - num, 2.2204460492503131E-16);
      }
      pr += dv1[j] * pr_cond;
    }
    PrY_data[iy] = fmax(pr, 2.2204460492503131E-16);
    /*  Lemma-1 chain-rule score over min(p, n+K-1) effective coordinates */
    /*  (the n sub-plot linear predictors and the K-1 cutpoints), mapped to
     * theta by */
    /*  the chain rule. Reproduces the all-parameter finite-difference score
     * exactly. */
    i1 = r->size[0];
    r->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(r, i1);
    r1 = r->data;
    for (i1 = 0; i1 < e_loop_ub; i1++) {
      r1[i1] = 0.0;
    }
    i1 = alpha0->size[0] * alpha0->size[1];
    alpha0->size[0] = 1;
    alpha0->size[1] = loop_ub_tmp;
    emxEnsureCapacity_real_T(alpha0, i1);
    y_data = alpha0->data;
    for (i1 = 0; i1 < loop_ub_tmp; i1++) {
      y_data[i1] = theta_data[i1];
    }
    i1 = eta0->size[0];
    eta0->size[0] = b_loop_ub;
    emxEnsureCapacity_real_T(eta0, i1);
    eta0_data = eta0->data;
    for (b_i = 0; b_i <= b_mc; b_i++) {
      eta0_data[b_i] = 0.0;
    }
    for (k = 0; k < b_inner; k++) {
      aoffset = k * Xwp->size[0];
      for (b_i = 0; b_i <= b_mc; b_i++) {
        eta0_data[b_i] += Xwp_data[aoffset + b_i] * theta_data[i2 + k];
      }
    }
    i1 = d_alpha->size[0];
    d_alpha->size[0] = K - 1;
    emxEnsureCapacity_real_T(d_alpha, i1);
    y_data = d_alpha->data;
    for (k = 0; k <= K - 2; k++) {
      i1 = ap->size[0] * ap->size[1];
      ap->size[0] = 1;
      ap->size[1] = loop_ub_tmp;
      emxEnsureCapacity_real_T(ap, i1);
      ap_data = ap->data;
      i1 = am->size[0] * am->size[1];
      am->size[0] = 1;
      am->size[1] = loop_ub_tmp;
      emxEnsureCapacity_real_T(am, i1);
      eta_data = am->data;
      for (i1 = 0; i1 < loop_ub_tmp; i1++) {
        ap_data[i1] = theta_data[i1];
        eta_data[i1] = theta_data[i1];
      }
      ap_data[k] = theta_data[k] + 0.0001;
      eta_data[k] = theta_data[k] - 0.0001;
      y_data[k] = (log(fmax(GLMM_ordinal_marginalPMF_eta(y, eta0, ap, b_s2, K),
                            1.0E-16)) -
                   log(fmax(GLMM_ordinal_marginalPMF_eta(y, eta0, am, b_s2, K),
                            1.0E-16))) /
                  0.0002;
    }
    for (i1 = 0; i1 < loop_ub_tmp; i1++) {
      r1[i1] = y_data[i1];
    }
    if (q <= Xwp->size[0]) {
      i1 = (int)q;
      for (b_r = 0; b_r < i1; b_r++) {
        aoffset = i3 - i2;
        i4 = em->size[0];
        em->size[0] = aoffset;
        emxEnsureCapacity_real_T(em, i4);
        ap_data = em->data;
        for (i4 = 0; i4 < aoffset; i4++) {
          ap_data[i4] = theta_data[i2 + i4];
        }
        num = theta_data[i2 + b_r];
        ap_data[b_r] = num + 0.0001;
        i4 = bm->size[0];
        bm->size[0] = aoffset;
        emxEnsureCapacity_real_T(bm, i4);
        y_data = bm->data;
        for (i4 = 0; i4 < aoffset; i4++) {
          y_data[i4] = theta_data[i2 + i4];
        }
        y_data[b_r] = num - 0.0001;
        j = Xwp->size[1];
        i4 = eta->size[0];
        eta->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(eta, i4);
        eta_data = eta->data;
        for (b_i = 0; b_i <= n_tmp; b_i++) {
          eta_data[b_i] = 0.0;
        }
        for (k = 0; k < j; k++) {
          aoffset = k * Xwp->size[0];
          for (b_i = 0; b_i <= n_tmp; b_i++) {
            eta_data[b_i] += Xwp_data[aoffset + b_i] * ap_data[k];
          }
        }
        num = GLMM_ordinal_marginalPMF_eta(y, eta, alpha0, b_s2, K);
        i4 = eta->size[0];
        eta->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(eta, i4);
        eta_data = eta->data;
        for (b_i = 0; b_i <= n_tmp; b_i++) {
          eta_data[b_i] = 0.0;
        }
        for (k = 0; k < j; k++) {
          aoffset = k * Xwp->size[0];
          for (b_i = 0; b_i <= n_tmp; b_i++) {
            eta_data[b_i] += Xwp_data[aoffset + b_i] * y_data[k];
          }
        }
        r1[(int)(((double)K - 1.0) + ((double)b_r + 1.0)) - 1] =
            (log(fmax(num, 1.0E-16)) -
             log(fmax(GLMM_ordinal_marginalPMF_eta(y, eta, alpha0, b_s2, K),
                      1.0E-16))) /
            0.0002;
      }
    } else {
      i1 = d_eta->size[0];
      d_eta->size[0] = b_loop_ub;
      emxEnsureCapacity_real_T(d_eta, i1);
      y_data = d_eta->data;
      for (j = 0; j < b_loop_ub; j++) {
        i1 = eta->size[0];
        eta->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(eta, i1);
        eta_data = eta->data;
        i1 = em->size[0];
        em->size[0] = b_loop_ub;
        emxEnsureCapacity_real_T(em, i1);
        ap_data = em->data;
        for (i1 = 0; i1 < b_loop_ub; i1++) {
          eta_data[i1] = eta0_data[i1];
          ap_data[i1] = eta0_data[i1];
        }
        eta_data[j] = eta0_data[j] + 0.0001;
        ap_data[j] = eta0_data[j] - 0.0001;
        y_data[j] =
            (log(fmax(GLMM_ordinal_marginalPMF_eta(y, eta, alpha0, b_s2, K),
                      1.0E-16)) -
             log(fmax(GLMM_ordinal_marginalPMF_eta(y, em, alpha0, b_s2, K),
                      1.0E-16))) /
            0.0002;
      }
      if (((double)K - 1.0) + 1.0 > d) {
        i1 = 0;
        i4 = 0;
      } else {
        i1 = (int)(((double)K - 1.0) + 1.0) - 1;
        i4 = (int)d;
      }
      j = Xwp->size[1] - 1;
      aoffset = eta->size[0];
      eta->size[0] = Xwp->size[1];
      emxEnsureCapacity_real_T(eta, aoffset);
      eta_data = eta->data;
      for (b_i = 0; b_i <= j; b_i++) {
        eta_data[b_i] = 0.0;
      }
      for (k = 0; k < b_loop_ub; k++) {
        for (b_i = 0; b_i <= j; b_i++) {
          eta_data[b_i] += Xwp_data[b_i * Xwp->size[0] + k] * y_data[k];
        }
      }
      aoffset = i4 - i1;
      for (i4 = 0; i4 < aoffset; i4++) {
        r1[i1 + i4] = eta_data[i4];
      }
    }
    if (b) {
      num = theta_data[theta->size[0] - 1];
      r1[theta->size[0] - 1] =
          (log(fmax(
               GLMM_ordinal_marginalPMF_eta(y, eta0, alpha0, num + 0.0001, K),
               1.0E-16)) -
           log(fmax(
               GLMM_ordinal_marginalPMF_eta(y, eta0, alpha0, num - 0.0001, K),
               1.0E-16))) /
          0.0002;
    }
    for (i1 = 0; i1 < c_loop_ub; i1++) {
      Scores_data[i1 + Scores->size[0] * iy] = r1[i1];
    }
  }
  emxFree_real_T(&em);
  emxFree_real_T(&d_eta);
  emxFree_real_T(&bm);
  emxFree_real_T(&am);
  emxFree_real_T(&ap);
  emxFree_real_T(&d_alpha);
  emxFree_real_T(&eta0);
  emxFree_real_T(&alpha0);
  emxFree_real_T(&eta);
  emxFree_real_T(&r);
  emxFree_real_T(&y);
  for (i = 0; i < loop_ub; i++) {
    num = PrY_data[i];
    PrY_data[i] = fmax(num, 2.2204460492503131E-16);
  }
  num = blockedSummation(PrY, PrY->size[0]);
  for (i = 0; i < loop_ub; i++) {
    PrY_data[i] /= num;
  }
  i = b_I->size[0] * b_I->size[1];
  b_I->size[0] = theta->size[0];
  b_I->size[1] = theta->size[0];
  emxEnsureCapacity_real_T(b_I, i);
  y_data = b_I->data;
  b_loop_ub = theta->size[0] * theta->size[0];
  for (i = 0; i < b_loop_ub; i++) {
    y_data[i] = 0.0;
  }
  for (iy = 0; iy < loop_ub; iy++) {
    loop_ub_tmp = Scores->size[0];
    if ((b_I->size[0] == Scores->size[0]) &&
        (Scores->size[0] == b_I->size[1])) {
      i = allY->size[0] * allY->size[1];
      allY->size[0] = Scores->size[0];
      allY->size[1] = Scores->size[0];
      emxEnsureCapacity_real_T(allY, i);
      allY_data = allY->data;
      for (i = 0; i < loop_ub_tmp; i++) {
        for (i1 = 0; i1 < loop_ub_tmp; i1++) {
          allY_data[i1 + allY->size[0] * i] =
              Scores_data[i1 + Scores->size[0] * iy] *
              Scores_data[i + Scores->size[0] * iy];
        }
      }
      b_loop_ub = b_I->size[0] * b_I->size[1];
      for (i = 0; i < b_loop_ub; i++) {
        y_data[i] += PrY_data[iy] * allY_data[i];
      }
    } else {
      binary_expand_op_10(b_I, PrY, iy, Scores);
      y_data = b_I->data;
    }
  }
  emxFree_real_T(&Scores);
  emxFree_real_T(&PrY);
  emxFree_real_T(&allY);
}

/*
 * Arguments    : double m
 *                const emxArray_real_T *n
 *                double N
 *                const emxArray_real_T *weights
 *                double p
 *                const char crit_mode_data[]
 *                const int crit_mode_size[2]
 *                double nvars
 *                const emxArray_real_T *lb
 *                const emxArray_real_T *ub
 *                const emxArray_real_T *wp_combos
 *                const emxArray_real_T *sp_combos
 *                const emxArray_real_T *thetaGrid
 *                int K_int
 *                double q
 *                const double sigma2_fixed_data[]
 *                const int sigma2_fixed_size[2]
 *                const double lambda_fixed_data[]
 *                const int lambda_fixed_size[2]
 *                double copulaType
 *                bool is_glmm_approx
 *                bool is_glmm_exact
 *                bool is_copula_pcl
 *                bool is_copula_pcl_godambe
 *                bool is_indep_glm
 *                const emxArray_cell_wrap_0 *modelTerms
 *                double num_starts
 *                bool has_start
 *                const emxArray_real_T *start_idx_vec
 *                double swap_moves
 *                double best_idx_data[]
 *                emxArray_real_T *best_idxs
 *                double best_crits_data[]
 *                double *best_crit
 *                int *best_crits_size
 * Return Type  : int
 */
static int coordinate_exchange_otf(
    double m, const emxArray_real_T *n, double N,
    const emxArray_real_T *weights, double p, const char crit_mode_data[],
    const int crit_mode_size[2], double nvars, const emxArray_real_T *lb,
    const emxArray_real_T *ub, const emxArray_real_T *wp_combos,
    const emxArray_real_T *sp_combos, const emxArray_real_T *thetaGrid,
    int K_int, double q, const double sigma2_fixed_data[],
    const int sigma2_fixed_size[2], const double lambda_fixed_data[],
    const int lambda_fixed_size[2], double copulaType, bool is_glmm_approx,
    bool is_glmm_exact, bool is_copula_pcl, bool is_copula_pcl_godambe,
    bool is_indep_glm, const emxArray_cell_wrap_0 *modelTerms,
    double num_starts, bool has_start, const emxArray_real_T *start_idx_vec,
    double swap_moves, double best_idx_data[], emxArray_real_T *best_idxs,
    double best_crits_data[], double *best_crit, int *best_crits_size)
{
  emxArray_real_T *block_of;
  emxArray_real_T *start_designs;
  double idx_data[5000];
  const double *lb_data;
  const double *n_data;
  const double *start_idx_vec_data;
  const double *ub_data;
  double best_val;
  double current_crit;
  double d1;
  double new_crit;
  double vb;
  double *best_idxs_data;
  double *block_of_data;
  double *start_designs_data;
  int a;
  int b;
  int b_start_idx;
  int best_idx_size;
  int i;
  int i1;
  int i2;
  int iter;
  int k;
  int loop_ub;
  int nx;
  unsigned int rr;
  int start_idx;
  int val;
  bool do_swaps;
  bool improved;
  start_idx_vec_data = start_idx_vec->data;
  ub_data = ub->data;
  lb_data = lb->data;
  n_data = n->data;
  num_starts = fmax(1.0, fmin(1024.0, rt_roundd_snf(num_starts)));
  *best_crits_size = (int)num_starts;
  for (i = 0; i < *best_crits_size; i++) {
    best_crits_data[i] = -1.0E+20;
  }
  best_idx_size = (int)nvars;
  i = best_idxs->size[0] * best_idxs->size[1];
  best_idxs->size[0] = (int)nvars;
  best_idxs->size[1] = *best_crits_size;
  emxEnsureCapacity_real_T(best_idxs, i);
  best_idxs_data = best_idxs->data;
  nx = (int)nvars * *best_crits_size;
  for (i = 0; i < nx; i++) {
    best_idxs_data[i] = 0.0;
  }
  emxInit_real_T(&start_designs, 2);
  i = start_designs->size[0] * start_designs->size[1];
  start_designs->size[0] = (int)nvars;
  start_designs->size[1] = *best_crits_size;
  emxEnsureCapacity_real_T(start_designs, i);
  start_designs_data = start_designs->data;
  for (i = 0; i < nx; i++) {
    start_designs_data[i] = 0.0;
  }
  emxInit_real_T(&block_of, 1);
  for (start_idx = 0; start_idx < *best_crits_size; start_idx++) {
    b_rand(nvars, block_of);
    block_of_data = block_of->data;
    if (ub->size[0] == 1) {
      i = lb->size[0];
    } else {
      i = ub->size[0];
    }
    if ((ub->size[0] == lb->size[0]) && (block_of->size[0] == i)) {
      nx = block_of->size[0];
      for (i = 0; i < nx; i++) {
        block_of_data[i] *= ub_data[i] - lb_data[i];
      }
    } else {
      binary_expand_op_5(block_of, ub, lb);
      block_of_data = block_of->data;
    }
    nx = block_of->size[0];
    for (k = 0; k < nx; k++) {
      block_of_data[k] = rt_roundd_snf(block_of_data[k]);
    }
    if (lb->size[0] == block_of->size[0]) {
      nx = start_designs->size[0];
      for (i = 0; i < nx; i++) {
        start_designs_data[i + start_designs->size[0] * start_idx] =
            lb_data[i] + block_of_data[i];
      }
    } else {
      binary_expand_op_4(start_designs, start_idx, lb, block_of);
      start_designs_data = start_designs->data;
    }
  }
  if (has_start) {
    nx = start_designs->size[0];
    for (i = 0; i < nx; i++) {
      start_designs_data[i] = start_idx_vec_data[i];
    }
    /*  warm start replaces restart 1 */
  }
  /*  Whole plot of each sub-plot row (for the optional swap moves) */
  nx = (int)N;
  i = block_of->size[0];
  block_of->size[0] = (int)N;
  emxEnsureCapacity_real_T(block_of, i);
  block_of_data = block_of->data;
  for (i = 0; i < nx; i++) {
    block_of_data[i] = 0.0;
  }
  rr = 0U;
  i = (int)m;
  for (start_idx = 0; start_idx < i; start_idx++) {
    nx = (int)n_data[start_idx];
    for (k = 0; k < nx; k++) {
      block_of_data[(int)(rr + (unsigned int)k)] = (double)start_idx + 1.0;
    }
    if (nx - 1 >= 0) {
      rr += (unsigned int)nx;
    }
  }
  do_swaps = (swap_moves > 0.0);
  nx = *best_crits_size - 1;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        new_crit, vb, best_val, iter, improved, current_crit, idx_data,        \
            loop_ub, i1, d1, i2, val, a, b)

  for (b_start_idx = 0; b_start_idx <= nx; b_start_idx++) {
    loop_ub = start_designs->size[0];
    for (i1 = 0; i1 < loop_ub; i1++) {
      idx_data[i1] =
          start_designs_data[i1 + start_designs->size[0] * b_start_idx];
    }
    current_crit = computeCriterion_otf(
        idx_data, m, n, N, weights, p, crit_mode_data, crit_mode_size,
        wp_combos, sp_combos, thetaGrid, K_int, q, sigma2_fixed_data,
        sigma2_fixed_size, lambda_fixed_data, lambda_fixed_size, copulaType,
        is_glmm_approx, is_glmm_exact, is_copula_pcl, is_copula_pcl_godambe,
        is_indep_glm, modelTerms);
    improved = true;
    iter = 0;
    while (improved && (iter < 120)) {
      improved = false;
      iter++;
      i1 = (int)nvars;
      for (loop_ub = 0; loop_ub < i1; loop_ub++) {
        d1 = idx_data[loop_ub];
        best_val = d1;
        vb = current_crit;
        i2 = (int)ub_data[loop_ub];
        for (val = 0; val < i2; val++) {
          if (!((double)val + 1.0 == d1)) {
            idx_data[loop_ub] = (double)val + 1.0;
            new_crit = computeCriterion_otf(
                idx_data, m, n, N, weights, p, crit_mode_data, crit_mode_size,
                wp_combos, sp_combos, thetaGrid, K_int, q, sigma2_fixed_data,
                sigma2_fixed_size, lambda_fixed_data, lambda_fixed_size,
                copulaType, is_glmm_approx, is_glmm_exact, is_copula_pcl,
                is_copula_pcl_godambe, is_indep_glm, modelTerms);
            if (new_crit > vb + 1.0E-9) {
              vb = new_crit;
              best_val = (double)val + 1.0;
            }
          }
        }
        if (best_val != d1) {
          idx_data[loop_ub] = best_val;
          current_crit = vb;
          improved = true;
        } else {
          idx_data[loop_ub] = d1;
        }
      }
      if (do_swaps) {
        /*  (v1.1.0) Swap the sub-plot settings of two runs in different whole
         */
        /*  plots, then the whole-plot settings of two whole plots. Coordinate
         */
        /*  exchange cannot make these moves without passing through a worse
         * design. */
        i1 = (int)(N - 1.0);
        for (a = 0; a < i1; a++) {
          i2 = (int)(N + (1.0 - (((double)a + 1.0) + 1.0)));
          for (b = 0; b < i2; b++) {
            best_val = (((double)a + 1.0) + 1.0) + (double)b;
            if (block_of_data[a] != block_of_data[(int)best_val - 1]) {
              loop_ub = (int)(m + ((double)a + 1.0)) - 1;
              d1 = idx_data[loop_ub];
              val = (int)(m + best_val) - 1;
              if (d1 != idx_data[val]) {
                vb = idx_data[val];
                idx_data[loop_ub] = vb;
                idx_data[val] = d1;
                new_crit = computeCriterion_otf(
                    idx_data, m, n, N, weights, p, crit_mode_data,
                    crit_mode_size, wp_combos, sp_combos, thetaGrid, K_int, q,
                    sigma2_fixed_data, sigma2_fixed_size, lambda_fixed_data,
                    lambda_fixed_size, copulaType, is_glmm_approx,
                    is_glmm_exact, is_copula_pcl, is_copula_pcl_godambe,
                    is_indep_glm, modelTerms);
                if (new_crit > current_crit + 1.0E-9) {
                  current_crit = new_crit;
                  improved = true;
                } else {
                  idx_data[loop_ub] = d1;
                  idx_data[val] = vb;
                }
              }
            }
          }
        }
        i1 = (int)(m - 1.0);
        for (a = 0; a < i1; a++) {
          i2 = (int)(m + (1.0 - (((double)a + 1.0) + 1.0)));
          for (b = 0; b < i2; b++) {
            best_val = (((double)a + 1.0) + 1.0) + (double)b;
            d1 = idx_data[(int)best_val - 1];
            if (idx_data[a] != d1) {
              vb = idx_data[a];
              idx_data[a] = d1;
              idx_data[(int)best_val - 1] = vb;
              new_crit = computeCriterion_otf(
                  idx_data, m, n, N, weights, p, crit_mode_data, crit_mode_size,
                  wp_combos, sp_combos, thetaGrid, K_int, q, sigma2_fixed_data,
                  sigma2_fixed_size, lambda_fixed_data, lambda_fixed_size,
                  copulaType, is_glmm_approx, is_glmm_exact, is_copula_pcl,
                  is_copula_pcl_godambe, is_indep_glm, modelTerms);
              if (new_crit > current_crit + 1.0E-9) {
                current_crit = new_crit;
                improved = true;
              } else {
                idx_data[a] = vb;
                idx_data[(int)best_val - 1] = d1;
              }
            }
          }
        }
      }
    }
    best_crits_data[b_start_idx] = current_crit;
    loop_ub = best_idxs->size[0];
    for (i1 = 0; i1 < loop_ub; i1++) {
      best_idxs_data[i1 + best_idxs->size[0] * b_start_idx] = idx_data[i1];
    }
  }
  emxFree_real_T(&block_of);
  emxFree_real_T(&start_designs);
  if (*best_crits_size <= 2) {
    if (*best_crits_size == 1) {
      *best_crit = best_crits_data[0];
      nx = 1;
    } else if ((best_crits_data[0] < best_crits_data[1]) ||
               (rtIsNaN(best_crits_data[0]) &&
                (!rtIsNaN(best_crits_data[1])))) {
      *best_crit = best_crits_data[1];
      nx = 2;
    } else {
      *best_crit = best_crits_data[0];
      nx = 1;
    }
  } else {
    if (!rtIsNaN(best_crits_data[0])) {
      nx = 1;
    } else {
      bool exitg1;
      nx = 0;
      k = 2;
      exitg1 = false;
      while ((!exitg1) && (k <= *best_crits_size)) {
        if (!rtIsNaN(best_crits_data[k - 1])) {
          nx = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (nx == 0) {
      *best_crit = best_crits_data[0];
      nx = 1;
    } else {
      *best_crit = best_crits_data[nx - 1];
      i = nx + 1;
      for (k = i; k <= *best_crits_size; k++) {
        double d;
        d = best_crits_data[k - 1];
        if (*best_crit < d) {
          *best_crit = d;
          nx = k;
        }
      }
    }
  }
  for (i = 0; i < best_idx_size; i++) {
    best_idx_data[i] = best_idxs_data[i + best_idxs->size[0] * (nx - 1)];
  }
  return best_idx_size;
}

/*
 * Arguments    : const double y[2]
 *                const double xb[2]
 *                const emxArray_real_T *alpha
 *                double lam
 *                double type
 *                int K
 * Return Type  : double
 */
static double copula_pmf_eta(const double y[2], const double xb[2],
                             const emxArray_real_T *alpha, double lam,
                             double type, int K)
{
  const double *alpha_data;
  double pr;
  int b_i;
  int k_idx;
  alpha_data = alpha->data;
  if (type == 0.0) {
    int i;
    int num_active;
    signed char active_idx[2];
    num_active = -1;
    active_idx[0] = 0;
    active_idx[1] = 0;
    if (y[0] > 0.0) {
      num_active = 0;
      active_idx[0] = 1;
    }
    if (y[1] > 0.0) {
      num_active++;
      active_idx[num_active] = 2;
    }
    pr = 0.0;
    i = (int)rt_powd_snf(2.0, (double)num_active + 1.0);
    for (b_i = 0; b_i < i; b_i++) {
      double TERM1;
      double temp;
      double w_sum;
      int bit;
      signed char W_current[2];
      bool exitg1;
      bool skip;
      temp = ((double)b_i + 1.0) - 1.0;
      W_current[0] = 0;
      W_current[1] = 0;
      w_sum = 0.0;
      for (k_idx = 0; k_idx <= num_active; k_idx++) {
        if (temp == 0.0) {
          bit = 0;
        } else {
          bit = (int)fmod(temp, 2.0);
        }
        W_current[active_idx[num_active - k_idx] - 1] = (signed char)bit;
        w_sum += (double)bit;
        temp /= 2.0;
        temp = floor(temp);
      }
      TERM1 = 1.0;
      skip = false;
      bit = 0;
      exitg1 = false;
      while ((!exitg1) && (bit < 2)) {
        temp = y[bit] - (double)W_current[bit];
        if (temp < 0.0) {
          temp = 0.0;
        } else if (temp >= (double)K - 1.0) {
          temp = 1.0;
        } else {
          temp =
              1.0 / (exp(-(alpha_data[(int)(temp + 1.0) - 1] + xb[bit])) + 1.0);
        }
        if (temp < 1.0E-10) {
          skip = true;
          exitg1 = true;
        } else {
          TERM1 *= exp(-lam * temp) - 1.0;
          bit++;
        }
      }
      if (!skip) {
        pr += rt_powd_snf(-1.0, w_sum) *
              (-(1.0 / lam) * log(TERM1 / (exp(-lam) - 1.0) + 1.0));
      }
    }
  } else {
    int i;
    int num_active;
    signed char active_idx[2];
    num_active = -1;
    active_idx[0] = 0;
    active_idx[1] = 0;
    if (y[0] > 0.0) {
      num_active = 0;
      active_idx[0] = 1;
    }
    if (y[1] > 0.0) {
      num_active++;
      active_idx[num_active] = 2;
    }
    pr = 0.0;
    i = (int)rt_powd_snf(2.0, (double)num_active + 1.0);
    for (b_i = 0; b_i < i; b_i++) {
      double TERM1;
      double temp;
      double w_sum;
      int bit;
      signed char W_current[2];
      bool exitg1;
      bool skip;
      temp = ((double)b_i + 1.0) - 1.0;
      W_current[0] = 0;
      W_current[1] = 0;
      w_sum = 0.0;
      for (k_idx = 0; k_idx <= num_active; k_idx++) {
        if (temp == 0.0) {
          bit = 0;
        } else {
          bit = (int)fmod(temp, 2.0);
        }
        W_current[active_idx[num_active - k_idx] - 1] = (signed char)bit;
        w_sum += (double)bit;
        temp /= 2.0;
        temp = floor(temp);
      }
      TERM1 = 0.0;
      skip = false;
      bit = 0;
      exitg1 = false;
      while ((!exitg1) && (bit < 2)) {
        temp = y[bit] - (double)W_current[bit];
        if (temp < 0.0) {
          temp = 0.0;
        } else if (temp >= (double)K - 1.0) {
          temp = 1.0;
        } else {
          temp =
              1.0 / (exp(-(alpha_data[(int)(temp + 1.0) - 1] + xb[bit])) + 1.0);
        }
        if (temp < 1.0E-10) {
          skip = true;
          exitg1 = true;
        } else {
          TERM1 += rt_powd_snf(temp, -lam);
          bit++;
        }
      }
      if (!skip) {
        pr += rt_powd_snf(-1.0, w_sum) *
              rt_powd_snf(fmax(TERM1 - 1.0, 0.0), -1.0 / lam);
      }
    }
  }
  return fmax(pr, 2.2204460492503131E-16);
}

/*
 * Map a starting design in factor levels (N rows; whole-plot factor
 *  columns first, then sub-plot factor columns) to the CE index vector
 *  [whole-plot combo per block; sub-plot combo per run].
 *
 * Arguments    : const emxArray_real_T *startX
 *                double m
 *                const emxArray_real_T *n
 *                double N
 *                const emxArray_real_T *wp_combos
 *                const emxArray_real_T *sp_combos
 *                emxArray_real_T *idx
 * Return Type  : void
 */
static void design_to_idx(const emxArray_real_T *startX, double m,
                          const emxArray_real_T *n, double N,
                          const emxArray_real_T *wp_combos,
                          const emxArray_real_T *sp_combos,
                          emxArray_real_T *idx)
{
  double x_data[40];
  const double *n_data;
  const double *sp_combos_data;
  const double *startX_data;
  const double *wp_combos_data;
  double curr_start;
  double *idx_data;
  int x_size[2];
  int i;
  int i1;
  int k;
  int loop_ub;
  int sub;
  int w_tmp;
  int wp;
  int x_size_idx_1;
  sp_combos_data = sp_combos->data;
  wp_combos_data = wp_combos->data;
  n_data = n->data;
  startX_data = startX->data;
  w_tmp = wp_combos->size[1];
  loop_ub = (int)(m + N);
  i = idx->size[0];
  idx->size[0] = loop_ub;
  emxEnsureCapacity_real_T(idx, i);
  idx_data = idx->data;
  for (i = 0; i < loop_ub; i++) {
    idx_data[i] = 0.0;
  }
  curr_start = 1.0;
  i = (int)m;
  for (wp = 0; wp < i; wp++) {
    int c;
    bool b_x_data[40];
    bool exitg1;
    bool exitg2;
    bool y;
    idx_data[wp] = 0.0;
    c = 0;
    exitg1 = false;
    while ((!exitg1) && (c <= wp_combos->size[0] - 1)) {
      if (wp_combos->size[1] == w_tmp) {
        x_size[0] = 1;
        x_size[1] = w_tmp;
        for (i1 = 0; i1 < w_tmp; i1++) {
          x_data[i1] =
              wp_combos_data[c + wp_combos->size[0] * i1] -
              startX_data[((int)curr_start + startX->size[0] * i1) - 1];
        }
      } else {
        binary_expand_op_3(x_data, x_size, wp_combos, c, startX, curr_start,
                           w_tmp - 1);
      }
      loop_ub = x_size[1];
      x_size_idx_1 = x_size[1];
      for (k = 0; k < loop_ub; k++) {
        b_x_data[k] = (fabs(x_data[k]) < 1.0E-9);
      }
      y = true;
      k = 1;
      exitg2 = false;
      while ((!exitg2) && (k <= x_size_idx_1)) {
        if (!b_x_data[k - 1]) {
          y = false;
          exitg2 = true;
        } else {
          k++;
        }
      }
      if (y) {
        idx_data[wp] = (double)c + 1.0;
        exitg1 = true;
      } else {
        c++;
      }
    }
    i1 = (int)n_data[wp];
    for (sub = 0; sub < i1; sub++) {
      double r;
      int idx_tmp;
      r = (curr_start + ((double)sub + 1.0)) - 1.0;
      idx_tmp = (int)(m + r) - 1;
      idx_data[idx_tmp] = 0.0;
      c = 0;
      exitg1 = false;
      while ((!exitg1) && (c <= sp_combos->size[0] - 1)) {
        x_size_idx_1 = w_tmp + sp_combos->size[1];
        if (w_tmp + 1 > x_size_idx_1) {
          k = 0;
          x_size_idx_1 = 0;
        } else {
          k = w_tmp;
        }
        if (sp_combos->size[1] == x_size_idx_1 - k) {
          x_size[0] = 1;
          loop_ub = sp_combos->size[1];
          x_size[1] = sp_combos->size[1];
          for (x_size_idx_1 = 0; x_size_idx_1 < loop_ub; x_size_idx_1++) {
            x_data[x_size_idx_1] =
                sp_combos_data[c + sp_combos->size[0] * x_size_idx_1] -
                startX_data[((int)r + startX->size[0] * (k + x_size_idx_1)) -
                            1];
          }
        } else {
          binary_expand_op_2(x_data, x_size, sp_combos, c, startX, r, k,
                             x_size_idx_1 - 1);
        }
        loop_ub = x_size[1];
        x_size_idx_1 = x_size[1];
        for (k = 0; k < loop_ub; k++) {
          b_x_data[k] = (fabs(x_data[k]) < 1.0E-9);
        }
        y = true;
        k = 1;
        exitg2 = false;
        while ((!exitg2) && (k <= x_size_idx_1)) {
          if (!b_x_data[k - 1]) {
            y = false;
            exitg2 = true;
          } else {
            k++;
          }
        }
        if (y) {
          idx_data[idx_tmp] = (double)c + 1.0;
          exitg1 = true;
        } else {
          c++;
        }
      }
    }
    curr_start += n_data[wp];
  }
}

/*
 * Arguments    : const double y[2]
 *                const emxArray_real_T *Xwp
 *                const emxArray_real_T *th
 *                int K
 *                double q
 *                double type
 *                const double lambda_fixed_data[]
 *                const int lambda_fixed_size[2]
 * Return Type  : double
 */
static double evaluate_copula_pmf(const double y[2], const emxArray_real_T *Xwp,
                                  const emxArray_real_T *th, int K, double q,
                                  double type, const double lambda_fixed_data[],
                                  const int lambda_fixed_size[2])
{
  const double *Xwp_data;
  const double *th_data;
  double lam;
  double pr;
  int b_i;
  int i;
  int k;
  th_data = th->data;
  Xwp_data = Xwp->data;
  if (((double)K - 1.0) + 1.0 > ((double)K - 1.0) + q) {
    i = 0;
  } else {
    i = (int)(((double)K - 1.0) + 1.0) - 1;
  }
  if ((lambda_fixed_size[0] == 0) || (lambda_fixed_size[1] == 0)) {
    lam = th_data[th->size[0] - 1];
  } else {
    lam = lambda_fixed_data[0];
  }
  if (type == 0.0) {
    double xb[2];
    double temp;
    int aoffset;
    int bit;
    signed char active_idx[2];
    bit = Xwp->size[1];
    xb[0] = 0.0;
    xb[1] = 0.0;
    for (k = 0; k < bit; k++) {
      aoffset = k << 1;
      temp = th_data[i + k];
      xb[0] += Xwp_data[aoffset] * temp;
      xb[1] += Xwp_data[aoffset + 1] * temp;
    }
    aoffset = -1;
    active_idx[0] = 0;
    active_idx[1] = 0;
    if (y[0] > 0.0) {
      aoffset = 0;
      active_idx[0] = 1;
    }
    if (y[1] > 0.0) {
      aoffset++;
      active_idx[aoffset] = 2;
    }
    pr = 0.0;
    i = (int)rt_powd_snf(2.0, (double)aoffset + 1.0);
    for (b_i = 0; b_i < i; b_i++) {
      double TERM1;
      double w_sum;
      signed char W_current[2];
      bool exitg1;
      bool skip;
      temp = ((double)b_i + 1.0) - 1.0;
      W_current[0] = 0;
      W_current[1] = 0;
      w_sum = 0.0;
      for (k = 0; k <= aoffset; k++) {
        if (temp == 0.0) {
          bit = 0;
        } else {
          bit = (int)fmod(temp, 2.0);
        }
        W_current[active_idx[aoffset - k] - 1] = (signed char)bit;
        w_sum += (double)bit;
        temp /= 2.0;
        temp = floor(temp);
      }
      TERM1 = 1.0;
      skip = false;
      bit = 0;
      exitg1 = false;
      while ((!exitg1) && (bit < 2)) {
        temp = y[bit] - (double)W_current[bit];
        if (temp < 0.0) {
          temp = 0.0;
        } else if (temp >= (double)K - 1.0) {
          temp = 1.0;
        } else {
          temp = 1.0 / (exp(-(th_data[(int)(temp + 1.0) - 1] + xb[bit])) + 1.0);
        }
        if (temp < 1.0E-10) {
          skip = true;
          exitg1 = true;
        } else {
          TERM1 *= exp(-lam * temp) - 1.0;
          bit++;
        }
      }
      if (!skip) {
        pr += rt_powd_snf(-1.0, w_sum) *
              (-(1.0 / lam) * log(TERM1 / (exp(-lam) - 1.0) + 1.0));
      }
    }
  } else {
    double xb[2];
    double temp;
    int aoffset;
    int bit;
    signed char active_idx[2];
    bit = Xwp->size[1];
    xb[0] = 0.0;
    xb[1] = 0.0;
    for (k = 0; k < bit; k++) {
      aoffset = k << 1;
      temp = th_data[i + k];
      xb[0] += Xwp_data[aoffset] * temp;
      xb[1] += Xwp_data[aoffset + 1] * temp;
    }
    aoffset = -1;
    active_idx[0] = 0;
    active_idx[1] = 0;
    if (y[0] > 0.0) {
      aoffset = 0;
      active_idx[0] = 1;
    }
    if (y[1] > 0.0) {
      aoffset++;
      active_idx[aoffset] = 2;
    }
    pr = 0.0;
    i = (int)rt_powd_snf(2.0, (double)aoffset + 1.0);
    for (b_i = 0; b_i < i; b_i++) {
      double TERM1;
      double w_sum;
      signed char W_current[2];
      bool exitg1;
      bool skip;
      temp = ((double)b_i + 1.0) - 1.0;
      W_current[0] = 0;
      W_current[1] = 0;
      w_sum = 0.0;
      for (k = 0; k <= aoffset; k++) {
        if (temp == 0.0) {
          bit = 0;
        } else {
          bit = (int)fmod(temp, 2.0);
        }
        W_current[active_idx[aoffset - k] - 1] = (signed char)bit;
        w_sum += (double)bit;
        temp /= 2.0;
        temp = floor(temp);
      }
      TERM1 = 0.0;
      skip = false;
      bit = 0;
      exitg1 = false;
      while ((!exitg1) && (bit < 2)) {
        temp = y[bit] - (double)W_current[bit];
        if (temp < 0.0) {
          temp = 0.0;
        } else if (temp >= (double)K - 1.0) {
          temp = 1.0;
        } else {
          temp = 1.0 / (exp(-(th_data[(int)(temp + 1.0) - 1] + xb[bit])) + 1.0);
        }
        if (temp < 1.0E-10) {
          skip = true;
          exitg1 = true;
        } else {
          TERM1 += rt_powd_snf(temp, -lam);
          bit++;
        }
      }
      if (!skip) {
        pr += rt_powd_snf(-1.0, w_sum) *
              rt_powd_snf(fmax(TERM1 - 1.0, 0.0), -1.0 / lam);
      }
    }
  }
  return fmax(pr, 2.2204460492503131E-16);
}

/*
 * Arguments    : const cell_wrap_0 levelSets_data[]
 *                const int levelSets_size[2]
 *                emxArray_real_T *combos
 * Return Type  : double
 */
static double generate_combos(const cell_wrap_0 levelSets_data[],
                              const int levelSets_size[2],
                              emxArray_real_T *combos)
{
  double n_combos;
  double *combos_data;
  int b_i;
  int combos_tmp;
  int i;
  int i1;
  int j;
  n_combos = 1.0;
  i = levelSets_size[1];
  for (b_i = 0; b_i < i; b_i++) {
    n_combos *= (double)levelSets_data[b_i].f1->size[1];
  }
  i1 = (int)n_combos;
  combos_tmp = combos->size[0] * combos->size[1];
  combos->size[0] = (int)n_combos;
  combos->size[1] = levelSets_size[1];
  emxEnsureCapacity_real_T(combos, combos_tmp);
  combos_data = combos->data;
  for (b_i = 0; b_i < i1; b_i++) {
    double temp;
    temp = ((double)b_i + 1.0) - 1.0;
    for (j = 0; j < i; j++) {
      combos_tmp = levelSets_data[j].f1->size[1];
      combos_data[b_i + combos->size[0] * j] =
          levelSets_data[j].f1->data[(int)(b_mod(temp, combos_tmp) + 1.0) - 1];
      temp /= (double)combos_tmp;
      temp = floor(temp);
    }
  }
  return n_combos;
}

/*
 * Arguments    : emxArray_real_T *in1
 *                const emxArray_real_T *in2
 * Return Type  : void
 */
static void plus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  i = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in2->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          in1_data[i1 * stride_0_0 + in1->size[0] * aux_0_1] +
          in2_data[i1 * stride_1_0 + in2->size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  i = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, i);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(&b_in1);
}

/*
 * Arguments    : const double idx_data[]
 *                double m
 *                const emxArray_real_T *n
 *                double N
 *                const emxArray_real_T *wp_combos
 *                const emxArray_real_T *sp_combos
 *                const emxArray_cell_wrap_0 *modelTerms
 *                double q
 *                emxArray_real_T *X
 * Return Type  : void
 */
static void reconstruct_design(const double idx_data[], double m,
                               const emxArray_real_T *n, double N,
                               const emxArray_real_T *wp_combos,
                               const emxArray_real_T *sp_combos,
                               const emxArray_cell_wrap_0 *modelTerms, double q,
                               emxArray_real_T *X)
{
  emxArray_real_T *idx_sp;
  emxArray_real_T *idx_wp;
  emxArray_real_T *r;
  const double *n_data;
  const double *sp_combos_data;
  const double *wp_combos_data;
  double curr_start;
  double *X_data;
  double *idx_sp_data;
  double *idx_wp_data;
  double *r1;
  int sp_combos_size[2];
  int wp_combos_size[2];
  int b_i;
  int i;
  int i1;
  int i2;
  int loop_ub_tmp;
  int sub;
  int wp;
  sp_combos_data = sp_combos->data;
  wp_combos_data = wp_combos->data;
  n_data = n->data;
  i = (int)m;
  emxInit_real_T(&idx_wp, 1);
  i1 = idx_wp->size[0];
  idx_wp->size[0] = (int)m;
  emxEnsureCapacity_real_T(idx_wp, i1);
  idx_wp_data = idx_wp->data;
  for (b_i = 0; b_i < i; b_i++) {
    idx_wp_data[b_i] = idx_data[b_i];
  }
  i1 = (int)N;
  emxInit_real_T(&idx_sp, 1);
  i2 = idx_sp->size[0];
  idx_sp->size[0] = (int)N;
  emxEnsureCapacity_real_T(idx_sp, i2);
  idx_sp_data = idx_sp->data;
  for (b_i = 0; b_i < i1; b_i++) {
    idx_sp_data[b_i] = idx_data[(int)(m + ((double)b_i + 1.0)) - 1];
  }
  i1 = X->size[0] * X->size[1];
  X->size[0] = (int)N;
  loop_ub_tmp = (int)q;
  X->size[1] = (int)q;
  emxEnsureCapacity_real_T(X, i1);
  X_data = X->data;
  b_i = (int)N * (int)q;
  for (i1 = 0; i1 < b_i; i1++) {
    X_data[i1] = 0.0;
  }
  curr_start = 1.0;
  emxInit_real_T(&r, 2);
  for (wp = 0; wp < i; wp++) {
    i1 = (int)n_data[wp];
    if (i1 - 1 >= 0) {
      wp_combos_size[0] = 1;
      sp_combos_size[0] = 1;
    }
    for (sub = 0; sub < i1; sub++) {
      double b_sp_combos_data[20];
      double b_wp_combos_data[20];
      double row_idx;
      row_idx = (curr_start + ((double)sub + 1.0)) - 1.0;
      b_i = wp_combos->size[1];
      wp_combos_size[1] = wp_combos->size[1];
      for (i2 = 0; i2 < b_i; i2++) {
        b_wp_combos_data[i2] =
            wp_combos_data[((int)idx_wp_data[wp] + wp_combos->size[0] * i2) -
                           1];
      }
      b_i = sp_combos->size[1];
      sp_combos_size[1] = sp_combos->size[1];
      for (i2 = 0; i2 < b_i; i2++) {
        b_sp_combos_data[i2] =
            sp_combos_data[((int)idx_sp_data[(int)row_idx - 1] +
                            sp_combos->size[0] * i2) -
                           1];
      }
      build_model_row(b_wp_combos_data, wp_combos_size, b_sp_combos_data,
                      sp_combos_size, modelTerms, r);
      r1 = r->data;
      for (i2 = 0; i2 < loop_ub_tmp; i2++) {
        X_data[((int)row_idx + X->size[0] * i2) - 1] = r1[i2];
      }
    }
    curr_start += n_data[wp];
  }
  emxFree_real_T(&r);
  emxFree_real_T(&idx_sp);
  emxFree_real_T(&idx_wp);
}

/*
 * Arguments    : double u
 * Return Type  : double
 */
static double rt_roundd_snf(double u)
{
  double y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }
  return y;
}

/*
 * Arguments    : double linpred
 *                const emxArray_real_T *alpha
 *                int K
 *                const emxArray_real_T *xrow
 *                emxArray_real_T *I1
 * Return Type  : void
 */
static void univariateOrdinalFisher(double linpred,
                                    const emxArray_real_T *alpha, int K,
                                    const emxArray_real_T *xrow,
                                    emxArray_real_T *I1)
{
  emxArray_real_T *I_loc;
  emxArray_real_T *J;
  emxArray_real_T *U_c;
  emxArray_real_T *th0;
  emxArray_real_T *th1;
  emxArray_real_T *y;
  const double *alpha_data;
  const double *xrow_data;
  double F_up;
  double *I_loc_data;
  double *J_data;
  double *U_c_data;
  double *th0_data;
  double *th1_data;
  int b_i;
  int b_loop_ub;
  int boffset;
  int coffset;
  int i;
  int j;
  int k;
  int loop_ub;
  int mc;
  xrow_data = xrow->data;
  alpha_data = alpha->data;
  emxInit_real_T(&I_loc, 2);
  i = I_loc->size[0] * I_loc->size[1];
  coffset = (int)(((double)K - 1.0) + 1.0);
  I_loc->size[0] = coffset;
  I_loc->size[1] = K;
  emxEnsureCapacity_real_T(I_loc, i);
  I_loc_data = I_loc->data;
  loop_ub = coffset * K;
  for (i = 0; i < loop_ub; i++) {
    I_loc_data[i] = 0.0;
  }
  emxInit_real_T(&th0, 1);
  loop_ub = alpha->size[1] + 1;
  i = th0->size[0];
  th0->size[0] = alpha->size[1] + 1;
  emxEnsureCapacity_real_T(th0, i);
  th0_data = th0->data;
  th0_data[0] = linpred;
  b_loop_ub = alpha->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    th0_data[i + 1] = alpha_data[i];
  }
  emxInit_real_T(&U_c, 1);
  emxInit_real_T(&th1, 1);
  emxInit_real_T(&J, 2);
  for (boffset = 0; boffset < K; boffset++) {
    double F_lo;
    if (boffset >= (double)K - 1.0) {
      F_up = 1.0;
    } else {
      F_up = 1.0 / (exp(-(alpha_data[boffset] + linpred)) + 1.0);
    }
    if (boffset - 1 < 0) {
      F_lo = 0.0;
    } else if ((double)boffset - 1.0 >= (double)K - 1.0) {
      F_lo = 1.0;
    } else {
      F_lo = 1.0 / (exp(-(alpha_data[boffset - 1] + linpred)) + 1.0);
    }
    F_up = fmax(F_up - F_lo, 2.2204460492503131E-16);
    if (!(F_up < 1.0E-12)) {
      i = U_c->size[0];
      U_c->size[0] = K;
      emxEnsureCapacity_real_T(U_c, i);
      U_c_data = U_c->data;
      for (b_i = 0; b_i < K; b_i++) {
        double b_u;
        double c_u;
        double u;
        i = th1->size[0];
        th1->size[0] = loop_ub;
        emxEnsureCapacity_real_T(th1, i);
        th1_data = th1->data;
        for (i = 0; i < loop_ub; i++) {
          th1_data[i] = th0_data[i];
        }
        th1_data[b_i] = th0_data[b_i] + 0.0001;
        if (boffset >= (double)K - 1.0) {
          F_lo = 1.0;
        } else {
          F_lo =
              1.0 /
              (exp(-(th1_data[(th1->size[0] >= 2) + boffset] + th1_data[0])) +
               1.0);
        }
        if (boffset - 1 < 0) {
          u = 0.0;
        } else if ((double)boffset - 1.0 >= (double)K - 1.0) {
          u = 1.0;
        } else {
          if (th1->size[0] < 2) {
            i = -1;
          } else {
            i = 0;
          }
          u = 1.0 / (exp(-(th1_data[i + boffset] + th1_data[0])) + 1.0);
        }
        i = th1->size[0];
        th1->size[0] = loop_ub;
        emxEnsureCapacity_real_T(th1, i);
        th1_data = th1->data;
        for (i = 0; i < loop_ub; i++) {
          th1_data[i] = th0_data[i];
        }
        th1_data[b_i] = th0_data[b_i] - 0.0001;
        if (boffset >= (double)K - 1.0) {
          b_u = 1.0;
        } else {
          b_u = 1.0 /
                (exp(-(th1_data[(th1->size[0] >= 2) + boffset] + th1_data[0])) +
                 1.0);
        }
        if (boffset - 1 < 0) {
          c_u = 0.0;
        } else if ((double)boffset - 1.0 >= (double)K - 1.0) {
          c_u = 1.0;
        } else {
          if (th1->size[0] < 2) {
            i = -1;
          } else {
            i = 0;
          }
          c_u = 1.0 / (exp(-(th1_data[i + boffset] + th1_data[0])) + 1.0);
        }
        U_c_data[b_i] = (log(fmax(F_lo - u, 2.2204460492503131E-16)) -
                         log(fmax(b_u - c_u, 2.2204460492503131E-16))) /
                        0.0002;
      }
      b_loop_ub = U_c->size[0];
      if ((I_loc->size[0] == U_c->size[0]) &&
          (U_c->size[0] == I_loc->size[1])) {
        i = J->size[0] * J->size[1];
        J->size[0] = U_c->size[0];
        J->size[1] = U_c->size[0];
        emxEnsureCapacity_real_T(J, i);
        J_data = J->data;
        for (i = 0; i < b_loop_ub; i++) {
          for (coffset = 0; coffset < b_loop_ub; coffset++) {
            J_data[coffset + J->size[0] * i] = U_c_data[coffset] * U_c_data[i];
          }
        }
        b_loop_ub = I_loc->size[0] * I_loc->size[1];
        for (i = 0; i < b_loop_ub; i++) {
          I_loc_data[i] += F_up * J_data[i];
        }
      } else {
        binary_expand_op_9(I_loc, F_up, U_c);
        I_loc_data = I_loc->data;
      }
    }
  }
  emxFree_real_T(&th1);
  emxFree_real_T(&U_c);
  emxFree_real_T(&th0);
  i = J->size[0] * J->size[1];
  J->size[0] = K;
  mc = (int)((double)xrow->size[1] + ((double)K - 1.0));
  J->size[1] = mc;
  emxEnsureCapacity_real_T(J, i);
  J_data = J->data;
  loop_ub = K * mc;
  for (i = 0; i < loop_ub; i++) {
    J_data[i] = 0.0;
  }
  loop_ub = xrow->size[1];
  for (i = 0; i < loop_ub; i++) {
    J_data[J->size[0] * i] = xrow_data[i];
  }
  for (b_i = 0; b_i <= K - 2; b_i++) {
    J_data[(b_i + J->size[0] *
                      (int)((unsigned int)xrow->size[1] + (unsigned int)b_i)) +
           1] = 1.0;
  }
  b_loop_ub = J->size[0];
  loop_ub = I_loc->size[1];
  emxInit_real_T(&y, 2);
  i = y->size[0] * y->size[1];
  y->size[0] = mc;
  y->size[1] = I_loc->size[1];
  emxEnsureCapacity_real_T(y, i);
  th1_data = y->data;
  for (j = 0; j < loop_ub; j++) {
    coffset = j * mc;
    boffset = j * I_loc->size[0];
    for (b_i = 0; b_i < mc; b_i++) {
      th1_data[coffset + b_i] = 0.0;
    }
    for (k = 0; k < b_loop_ub; k++) {
      F_up = I_loc_data[boffset + k];
      for (b_i = 0; b_i < mc; b_i++) {
        i = coffset + b_i;
        th1_data[i] += J_data[b_i * J->size[0] + k] * F_up;
      }
    }
  }
  emxFree_real_T(&I_loc);
  mtimes(y, J, I1);
  emxFree_real_T(&y);
  emxFree_real_T(&J);
}

/*
 * Arguments    : double m
 *                emxArray_real_T *n
 *                double K
 *                const emxArray_real_T *priorMean
 *                const emxArray_real_T *priorCov
 *                double numPoints
 *                const char priorMethod_data[]
 *                const int priorMethod_size[2]
 *                const cell_wrap_0 wp_levelSets_data[]
 *                const int wp_levelSets_size[2]
 *                const cell_wrap_0 sp_levelSets_data[]
 *                const int sp_levelSets_size[2]
 *                const emxArray_cell_wrap_0 *modelTerms
 *                char evalMethod_data[]
 *                int evalMethod_size[2]
 *                char crit_mode_data[]
 *                int crit_mode_size[2]
 *                double copulaType
 *                double sigma2_fixed_data[]
 *                int sigma2_fixed_size[2]
 *                const double lambda_fixed_data[]
 *                int lambda_fixed_size[2]
 *                double seed
 *                double num_starts
 *                const emxArray_real_T *startX
 *                double swap_moves
 *                emxArray_real_T *optimalX
 *                double *optimalCrit
 *                emxArray_real_T *allDesigns
 *                double allCrits_data[]
 *                int allCrits_size[1]
 * Return Type  : void
 */
void DesignWizardVn_App_GapPrimary(
    double m, emxArray_real_T *n, double K, const emxArray_real_T *priorMean,
    const emxArray_real_T *priorCov, double numPoints,
    const char priorMethod_data[], const int priorMethod_size[2],
    const cell_wrap_0 wp_levelSets_data[], const int wp_levelSets_size[2],
    const cell_wrap_0 sp_levelSets_data[], const int sp_levelSets_size[2],
    const emxArray_cell_wrap_0 *modelTerms, char evalMethod_data[],
    int evalMethod_size[2], char crit_mode_data[], int crit_mode_size[2],
    double copulaType, double sigma2_fixed_data[], int sigma2_fixed_size[2],
    const double lambda_fixed_data[], int lambda_fixed_size[2], double seed,
    double num_starts, const emxArray_real_T *startX, double swap_moves,
    emxArray_real_T *optimalX, double *optimalCrit, emxArray_real_T *allDesigns,
    double allCrits_data[], int allCrits_size[1])
{
  static const char cv5[18] = {'c', 'o', 'p', 'u', 'l', 'a', '_', 'p', 'c',
                               'l', '_', 'g', 'o', 'd', 'a', 'm', 'b', 'e'};
  static const char b_cv[11] = {'g', 'l', 'm', 'm', '_', 'a',
                                'p', 'p', 'r', 'o', 'x'};
  static const char cv2[11] = {'g', 'l', 'm', 'm', '_', 'a',
                               'p', 'p', 'r', 'o', 'x'};
  static const char cv3[10] = {'g', 'l', 'm', 'm', '_',
                               'e', 'x', 'a', 'c', 't'};
  static const char cv4[10] = {'c', 'o', 'p', 'u', 'l',
                               'a', '_', 'p', 'c', 'l'};
  static const char cv6[9] = {'i', 'n', 'd', 'e', 'p', '_', 'g', 'l', 'm'};
  static const char cv1[7] = {'a', 'v', 'e', 'r', 'a', 'g', 'e'};
  emxArray_real_T *A;
  emxArray_real_T *allIdxs;
  emxArray_real_T *b_priorMean;
  emxArray_real_T *b_r;
  emxArray_real_T *nodes;
  emxArray_real_T *r1;
  emxArray_real_T *r2;
  emxArray_real_T *sp_combos;
  emxArray_real_T *start_idx_vec;
  emxArray_real_T *thetaGrid_gap;
  emxArray_real_T *ub;
  emxArray_real_T *weights;
  emxArray_real_T *wp_combos;
  double idxOpt_data[5000];
  const double *priorCov_data;
  const double *priorMean_data;
  double N;
  double num_pts;
  double num_sp_combos;
  double num_wp_combos;
  double nvars;
  double p;
  double *n_data;
  double *nodes_data;
  double *ub_data;
  double *weights_data;
  int b_n;
  int exitg1;
  int i;
  int i1;
  int ib;
  int k;
  int lastBlockLength;
  int nblocks;
  int nr_q;
  unsigned int r;
  bool has_start;
  bool is_copula_pcl;
  bool is_copula_pcl_godambe;
  bool is_glmm_approx;
  bool is_glmm_exact;
  bool is_indep_glm;
  (void)priorMethod_data;
  (void)priorMethod_size;
  if (!isInitialized_DesignWizardVn_App_GapPrimary) {
    DesignWizardVn_App_GapPrimary_initialize();
  }
  priorCov_data = priorCov->data;
  priorMean_data = priorMean->data;
  n_data = n->data;
  /*  =========================================================================
   */
  /*  DesignWizardVn_App_GapPrimary: Gap-Reparameterized Production Generator */
  /*  =========================================================================
   */
  /*  v4 production criterion for ordinal split-plot designs. This is the */
  /*  gap-reparameterized analogue of DesignWizardVn_App.m: the prior is */
  /*  specified directly on the unconstrained gap coordinates */
  /*  */
  /*    theta_gap = (alpha_1, log(Delta_1), log(Delta_2), beta_1, ..., beta_q)
   */
  /*  */
  /*  where Delta_k = alpha_{k+1} - alpha_k > 0. Inside the criterion */
  /*  evaluator, each GJS quadrature node is transformed back to cutpoint */
  /*  coordinates */
  /*  */
  /*    theta = (alpha_1, alpha_2, alpha_3, beta_1, ..., beta_q) */
  /*  */
  /*  with alpha_2 = alpha_1 + exp(log(Delta_1)) and alpha_3 = alpha_2 + */
  /*  exp(log(Delta_2)), so the cumulative-logit model evaluation is in its */
  /*  natural parameterization. The ordering constraint */
  /*  alpha_1 < alpha_2 < alpha_3 holds at every node by construction; the */
  /*  eps-clamps inside the Fisher evaluators (lines 306 of */
  /*  univariateOrdinalFisher, line 397 of GLMM_ordinal_marginalPMF_cg, line */
  /*  505 of evaluate_copula_pmf) are retained as defensive guards but are */
  /*  empirically never engaged under this entry point. */
  /*  */
  /*  Signature differences from DesignWizardVn_App.m: */
  /*    - priorMean is interpreted as gap-coordinate (1 x p) mean vector */
  /*    - priorCov  is interpreted as gap-coordinate (p x p) covariance */
  /*    - priorMethod = 'sampled' is NOT SUPPORTED in this entry point */
  /*      (the sampled-prior pathway requires a separate gap-coordinate */
  /*       MC sampler; left as future work) */
  /*    - All other arguments are identical to DesignWizardVn_App.m */
  /*  */
  /*  Coordinate-transformation rule (applied inside the prior-generation */
  /*  block before the thetaGrid is passed downstream): */
  /*  */
  /*    thetaGrid_gap(t, :)    = priorMean + nodes(t, :) * chol(priorCov) */
  /*    thetaGrid_cut(t, 1)    = thetaGrid_gap(t, 1)                          %
   * alpha_1 */
  /*    thetaGrid_cut(t, 2)    = thetaGrid_gap(t, 1) + exp(thetaGrid_gap(t, 2))
   */
  /*    thetaGrid_cut(t, 3)    = thetaGrid_cut(t, 2) + exp(thetaGrid_gap(t, 3))
   */
  /*    thetaGrid_cut(t, 4:p)  = thetaGrid_gap(t, 4:p)                        %
   * beta unchanged */
  /*  */
  /*  Limitations */
  /*  ----------- */
  /*  (1) Only priorMethod = 'quadrature' is supported. The 'sampled' branch */
  /*      was removed; gap-coordinate sampled-prior MC is straightforward but */
  /*      left as future work. */
  /*  */
  /*  (2) When sigma2_fixed = [] (i.e., sigma^2 is treated as a free parameter
   */
  /*      to be estimated rather than held fixed), this entry point still */
  /*      interprets the last component of priorMean/priorCov as the prior */
  /*      mean/variance of sigma^2 directly (NOT log sigma^2). A future */
  /*      refinement would reparameterize sigma^2 -> log sigma^2 in gap */
  /*      coordinates to make the variance prior positivity-respecting by */
  /*      construction; for now, that pathway inherits the same numerical */
  /*      guards as v3 (the `s2 <= 1e-8` check at line 369 of
   * computeFisher_GLMM_Approx). */
  /*      The same caveat applies to lambda when lambda_fixed = []. In the */
  /*      production use cases of the present paper, sigma^2 and lambda are */
  /*      always held fixed, so this limitation does not affect any reported */
  /*      results. */
  /*  */
  /*  Companion: DesignWizardVn_App.m (v3, cutpoint-coordinate primary) */
  /*  Build script: Compile_DesignWizardVn_GapPrimary_C_Fast.m */
  /*  =========================================================================
   */
  /*  ====================== DEFAULTS & ROUTING ====================== */
  if (evalMethod_size[1] == 0) {
    evalMethod_size[1] = 11;
    for (i = 0; i < 11; i++) {
      evalMethod_data[i] = b_cv[i];
    }
  }
  if (crit_mode_size[1] == 0) {
    crit_mode_size[0] = 1;
    crit_mode_size[1] = 7;
    for (i = 0; i < 7; i++) {
      crit_mode_data[i] = cv1[i];
    }
  }
  if ((sigma2_fixed_size[0] == 0) || (sigma2_fixed_size[1] == 0)) {
    sigma2_fixed_size[0] = 0;
    sigma2_fixed_size[1] = 0;
  }
  if ((lambda_fixed_size[0] == 0) || (lambda_fixed_size[1] == 0)) {
    lambda_fixed_size[0] = 0;
    lambda_fixed_size[1] = 0;
  }
  /*  v1.1.0: optional whole-plot swap moves (0 = standard coordinate exchange,
   * as in v1.0.0) */
  if (seed < 4.294967296E+9) {
    if (seed >= 0.0) {
      r = (unsigned int)seed;
    } else {
      r = 0U;
    }
  } else if (seed >= 4.294967296E+9) {
    r = MAX_uint32_T;
  } else {
    r = 0U;
  }
  if (r == 0U) {
    r = 5489U;
  }
  state[0] = r;
  for (nr_q = 0; nr_q < 623; nr_q++) {
    r = ((r ^ r >> 30U) * 1812433253U + (unsigned int)nr_q) + 1U;
    state[nr_q + 1] = r;
  }
  state[624] = 624U;
  is_glmm_approx = false;
  if (evalMethod_size[1] == 11) {
    nr_q = 0;
    do {
      exitg1 = 0;
      if (nr_q < 11) {
        if (cv[(unsigned char)evalMethod_data[nr_q] & 127] !=
            cv[(int)cv2[nr_q]]) {
          exitg1 = 1;
        } else {
          nr_q++;
        }
      } else {
        is_glmm_approx = true;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
  is_glmm_exact = false;
  if (evalMethod_size[1] == 10) {
    nr_q = 0;
    do {
      exitg1 = 0;
      if (nr_q < 10) {
        if (cv[(unsigned char)evalMethod_data[nr_q] & 127] !=
            cv[(int)cv3[nr_q]]) {
          exitg1 = 1;
        } else {
          nr_q++;
        }
      } else {
        is_glmm_exact = true;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
  is_copula_pcl = false;
  if (evalMethod_size[1] == 10) {
    nr_q = 0;
    do {
      exitg1 = 0;
      if (nr_q < 10) {
        if (cv[(unsigned char)evalMethod_data[nr_q] & 127] !=
            cv[(int)cv4[nr_q]]) {
          exitg1 = 1;
        } else {
          nr_q++;
        }
      } else {
        is_copula_pcl = true;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
  is_copula_pcl_godambe = false;
  if (evalMethod_size[1] == 18) {
    nr_q = 0;
    do {
      exitg1 = 0;
      if (nr_q < 18) {
        if (cv[(unsigned char)evalMethod_data[nr_q] & 127] !=
            cv[(int)cv5[nr_q]]) {
          exitg1 = 1;
        } else {
          nr_q++;
        }
      } else {
        is_copula_pcl_godambe = true;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
  is_indep_glm = false;
  if (evalMethod_size[1] == 9) {
    nr_q = 0;
    do {
      exitg1 = 0;
      if (nr_q < 9) {
        if (cv[(unsigned char)evalMethod_data[nr_q] & 127] !=
            cv[(int)cv6[nr_q]]) {
          exitg1 = 1;
        } else {
          nr_q++;
        }
      } else {
        is_indep_glm = true;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
  if (is_glmm_approx || is_glmm_exact) {
    has_start = true;
  } else {
    has_start = false;
  }
  num_pts = rt_roundd_snf(K);
  if (num_pts < 2.147483648E+9) {
    if (num_pts >= -2.147483648E+9) {
      i = (int)num_pts;
    } else {
      i = MIN_int32_T;
    }
  } else if (num_pts >= 2.147483648E+9) {
    i = MAX_int32_T;
  } else {
    i = 0;
  }
  /*  ====================== PARAMETER DIMENSIONS ====================== */
  if (is_glmm_approx) {
    if ((sigma2_fixed_size[0] == 0) || (sigma2_fixed_size[1] == 0)) {
      sigma2_fixed_size[0] = 1;
      sigma2_fixed_size[1] = 1;
      sigma2_fixed_data[0] = 1.0;
    }
    p = ((double)i - 1.0) + (double)modelTerms->size[1];
  } else if (is_indep_glm) {
    /*  Independence GLM has no variance and no dependence parameter */
    p = ((double)i - 1.0) + (double)modelTerms->size[1];
  } else if (has_start) {
    if ((sigma2_fixed_size[0] == 0) || (sigma2_fixed_size[1] == 0)) {
      p = (((double)i - 1.0) + (double)modelTerms->size[1]) + 1.0;
    } else {
      p = ((double)i - 1.0) + (double)modelTerms->size[1];
    }
  } else if ((lambda_fixed_size[0] == 0) || (lambda_fixed_size[1] == 0)) {
    p = (((double)i - 1.0) + (double)modelTerms->size[1]) + 1.0;
  } else {
    p = ((double)i - 1.0) + (double)modelTerms->size[1];
  }
  /*  ====================== PRIOR GENERATION (GAP-PRIMARY)
   * ====================== */
  /*  priorMean and priorCov are interpreted as the mean and covariance */
  /*  of the GAP-COORDINATE prior: */
  /*    theta_gap = (alpha_1, log(Delta_1), log(Delta_2), beta_1, ..., beta_q)
   */
  /*  Each GJS quadrature node is rescaled in gap coordinates, then */
  /*  transformed to cutpoint coordinates before being passed to the */
  /*  criterion evaluator. The transformation makes the ordering constraint */
  /*  alpha_1 < alpha_2 < alpha_3 hold by construction at every node. */
  /*  Prior integration rule. numPoints selects the rule: */
  /*    numPoints in [101, 999]: Gotwalt-Jones-Steinberg (2009) spherical-radial
   */
  /*        rule, nR = floor(numPoints/100) radii, nQ = numPoints - 100*nR
   * random */
  /*        rotations per radius (gjs_full_rule.m; 1 + nR*nQ*(p+1)(p+2) nodes).
   */
  /*    anything else (main.c passes 1000): the 2p-node axial rule. */
  emxInit_real_T(&nodes, 2);
  emxInit_real_T(&weights, 1);
  if ((numPoints >= 101.0) && (numPoints < 1000.0)) {
    nr_q = (int)floor(numPoints / 100.0);
    gjs_full_rule(p, nr_q, rt_roundd_snf(numPoints - 100.0 * (double)nr_q),
                  nodes, weights);
  } else {
    num_pts = 2.0 * p;
    nblocks = (int)num_pts;
    i1 = nodes->size[0] * nodes->size[1];
    nodes->size[0] = (int)num_pts;
    ib = (int)p;
    nodes->size[1] = (int)p;
    emxEnsureCapacity_real_T(nodes, i1);
    nodes_data = nodes->data;
    lastBlockLength = (int)num_pts * (int)p;
    for (i1 = 0; i1 < lastBlockLength; i1++) {
      nodes_data[i1] = 0.0;
    }
    i1 = weights->size[0];
    weights->size[0] = (int)num_pts;
    emxEnsureCapacity_real_T(weights, i1);
    weights_data = weights->data;
    for (i1 = 0; i1 < nblocks; i1++) {
      weights_data[i1] = 1.0 / num_pts;
    }
    num_pts = sqrt(p);
    for (b_n = 0; b_n < ib; b_n++) {
      nvars = 2.0 * ((double)b_n + 1.0);
      nodes_data[((int)(nvars - 1.0) + nodes->size[0] * b_n) - 1] = num_pts;
      nodes_data[((int)nvars + nodes->size[0] * b_n) - 1] = -num_pts;
    }
  }
  emxInit_real_T(&A, 2);
  i1 = A->size[0] * A->size[1];
  A->size[0] = priorCov->size[0];
  A->size[1] = priorCov->size[1];
  emxEnsureCapacity_real_T(A, i1);
  ub_data = A->data;
  lastBlockLength = priorCov->size[0] * priorCov->size[1];
  for (i1 = 0; i1 < lastBlockLength; i1++) {
    ub_data[i1] = priorCov_data[i1];
  }
  nr_q = priorCov->size[0];
  b_n = priorCov->size[1];
  if (nr_q <= b_n) {
    b_n = nr_q;
  }
  if (b_n != 0) {
    nr_q = xpotrf(b_n, A, priorCov->size[0]);
    ub_data = A->data;
    if (nr_q == 0) {
      nr_q = b_n;
    } else {
      nr_q--;
    }
    for (nblocks = 0; nblocks <= nr_q - 2; nblocks++) {
      i1 = nblocks + 2;
      for (b_n = i1; b_n <= nr_q; b_n++) {
        ub_data[(b_n + A->size[0] * nblocks) - 1] = 0.0;
      }
    }
  }
  emxInit_real_T(&b_priorMean, 2);
  i1 = b_priorMean->size[0] * b_priorMean->size[1];
  b_priorMean->size[0] = 1;
  lastBlockLength = priorMean->size[1];
  b_priorMean->size[1] = priorMean->size[1];
  emxEnsureCapacity_real_T(b_priorMean, i1);
  ub_data = b_priorMean->data;
  for (i1 = 0; i1 < lastBlockLength; i1++) {
    ub_data[i1] = priorMean_data[i1];
  }
  emxInit_real_T(&thetaGrid_gap, 2);
  repmat(b_priorMean, nodes->size[0], thetaGrid_gap);
  weights_data = thetaGrid_gap->data;
  emxFree_real_T(&b_priorMean);
  emxInit_real_T(&b_r, 2);
  mtimes(nodes, A, b_r);
  nodes_data = b_r->data;
  emxFree_real_T(&A);
  if ((thetaGrid_gap->size[0] == b_r->size[0]) &&
      (thetaGrid_gap->size[1] == b_r->size[1])) {
    lastBlockLength = thetaGrid_gap->size[0] * thetaGrid_gap->size[1];
    for (i1 = 0; i1 < lastBlockLength; i1++) {
      weights_data[i1] += nodes_data[i1];
    }
  } else {
    plus(thetaGrid_gap, b_r);
    weights_data = thetaGrid_gap->data;
  }
  emxFree_real_T(&b_r);
  /*  Gap-to-cutpoint transformation, generalized to arbitrary K: */
  /*    thetaGrid(:, 1)    = alpha_1                          = thetaGrid_gap(:,
   * 1) */
  /*    thetaGrid(:, j+1)  = alpha_j + exp(log(Delta_j))      for j
   * = 1..num_alphas-1 */
  /*    thetaGrid(:, k+1:p) = beta                            = thetaGrid_gap(:,
   * k+1:p), k=num_alphas */
  /*  This makes alpha_1 < alpha_2 < ... < alpha_{K-1} hold by construction. */
  lastBlockLength = thetaGrid_gap->size[0];
  i1 = nodes->size[0] * nodes->size[1];
  nodes->size[0] = thetaGrid_gap->size[0];
  nodes->size[1] = thetaGrid_gap->size[1];
  emxEnsureCapacity_real_T(nodes, i1);
  nodes_data = nodes->data;
  b_n = thetaGrid_gap->size[0] * thetaGrid_gap->size[1];
  for (i1 = 0; i1 < b_n; i1++) {
    nodes_data[i1] = weights_data[i1];
  }
  /*  allocate with same shape */
  for (i1 = 0; i1 < lastBlockLength; i1++) {
    nodes_data[i1] = weights_data[i1];
  }
  emxInit_real_T(&ub, 1);
  for (nblocks = 0; nblocks <= i - 3; nblocks++) {
    i1 = ub->size[0];
    ub->size[0] = lastBlockLength;
    emxEnsureCapacity_real_T(ub, i1);
    ub_data = ub->data;
    for (k = 0; k < lastBlockLength; k++) {
      ub_data[k] =
          exp(weights_data[k + thetaGrid_gap->size[0] * (nblocks + 1)]);
    }
    if (nodes->size[0] == ub->size[0]) {
      b_n = nodes->size[0];
      i1 = ub->size[0];
      ub->size[0] = nodes->size[0];
      emxEnsureCapacity_real_T(ub, i1);
      ub_data = ub->data;
      for (i1 = 0; i1 < b_n; i1++) {
        ub_data[i1] += nodes_data[i1 + nodes->size[0] * nblocks];
      }
      for (i1 = 0; i1 < b_n; i1++) {
        nodes_data[i1 + nodes->size[0] * (nblocks + 1)] = ub_data[i1];
      }
    } else {
      binary_expand_op(nodes, nblocks, ub);
      nodes_data = nodes->data;
    }
  }
  /*  regression-coefficient block: unchanged */
  if (((double)i - 1.0) + 1.0 > p) {
    i1 = 0;
    ib = 0;
    b_n = 0;
  } else {
    i1 = (int)(((double)i - 1.0) + 1.0) - 1;
    ib = (int)p;
    b_n = i1;
  }
  nblocks = ib - i1;
  for (ib = 0; ib < nblocks; ib++) {
    for (nr_q = 0; nr_q < lastBlockLength; nr_q++) {
      weights_data[nr_q + lastBlockLength * ib] =
          weights_data[nr_q + thetaGrid_gap->size[0] * (i1 + ib)];
    }
  }
  i1 = thetaGrid_gap->size[0] * thetaGrid_gap->size[1];
  thetaGrid_gap->size[1] = nblocks;
  emxEnsureCapacity_real_T(thetaGrid_gap, i1);
  weights_data = thetaGrid_gap->data;
  nr_q = nodes->size[0];
  for (i1 = 0; i1 < nblocks; i1++) {
    for (ib = 0; ib < nr_q; ib++) {
      nodes_data[ib + nodes->size[0] * (b_n + i1)] =
          weights_data[ib + nr_q * i1];
    }
  }
  emxFree_real_T(&thetaGrid_gap);
  emxInit_real_T(&wp_combos, 2);
  num_wp_combos =
      generate_combos(wp_levelSets_data, wp_levelSets_size, wp_combos);
  emxInit_real_T(&sp_combos, 2);
  num_sp_combos =
      generate_combos(sp_levelSets_data, sp_levelSets_size, sp_combos);
  /*  ====================== UNBALANCED SIZING ====================== */
  /*  Ensure n is explicitly a 1 x m row vector to match coder signature */
  if (n->size[1] == 1) {
    num_pts = n_data[0];
    i1 = n->size[0] * n->size[1];
    n->size[0] = 1;
    ib = (int)m;
    n->size[1] = (int)m;
    emxEnsureCapacity_real_T(n, i1);
    n_data = n->data;
    for (b_n = 0; b_n < ib; b_n++) {
      n_data[b_n] = num_pts;
    }
  }
  if (n->size[1] == 0) {
    N = 0.0;
  } else {
    if (n->size[1] <= 1024) {
      nr_q = n->size[1];
      lastBlockLength = 0;
      nblocks = 1;
    } else {
      nr_q = 1024;
      nblocks = (int)((unsigned int)n->size[1] >> 10);
      lastBlockLength = n->size[1] - (nblocks << 10);
      if (lastBlockLength > 0) {
        nblocks++;
      } else {
        lastBlockLength = 1024;
      }
    }
    N = n_data[0];
    for (k = 2; k <= nr_q; k++) {
      N += n_data[k - 1];
    }
    for (ib = 2; ib <= nblocks; ib++) {
      nr_q = (ib - 1) << 10;
      num_pts = n_data[nr_q];
      if (ib == nblocks) {
        b_n = lastBlockLength;
      } else {
        b_n = 1024;
      }
      for (k = 2; k <= b_n; k++) {
        num_pts += n_data[(nr_q + k) - 1];
      }
      N += num_pts;
    }
  }
  /*  ====================== OPTIMIZER SETUP ====================== */
  nvars = m + N;
  nblocks = (int)nvars;
  i1 = ub->size[0];
  ub->size[0] = (int)nvars;
  emxEnsureCapacity_real_T(ub, i1);
  ub_data = ub->data;
  for (i1 = 0; i1 < nblocks; i1++) {
    ub_data[i1] = 0.0;
  }
  i1 = (int)m;
  for (b_n = 0; b_n < i1; b_n++) {
    ub_data[b_n] = num_wp_combos;
  }
  i1 = (int)(nvars + (1.0 - (m + 1.0)));
  for (b_n = 0; b_n < i1; b_n++) {
    ub_data[(int)((m + 1.0) + (double)b_n) - 1] = num_sp_combos;
  }
  /*  Warm start: an optional N x (w+s) starting design in factor */
  /*  levels (whole-plot factors first, rows grouped by whole plot) replaces */
  /*  the random starting design of restart 1. The remaining restarts keep */
  /*  their random starts, so the random stream is unchanged. */
  emxInit_real_T(&start_idx_vec, 1);
  i1 = start_idx_vec->size[0];
  start_idx_vec->size[0] = (int)nvars;
  emxEnsureCapacity_real_T(start_idx_vec, i1);
  ub_data = start_idx_vec->data;
  for (i1 = 0; i1 < nblocks; i1++) {
    ub_data[i1] = 0.0;
  }
  has_start = ((startX->size[0] != 0) && (startX->size[1] != 0));
  if (has_start) {
    design_to_idx(startX, m, n, N, wp_combos, sp_combos, start_idx_vec);
  }
  emxInit_real_T(&r1, 1);
  i1 = r1->size[0];
  r1->size[0] = (int)nvars;
  emxEnsureCapacity_real_T(r1, i1);
  nodes_data = r1->data;
  for (i1 = 0; i1 < nblocks; i1++) {
    nodes_data[i1] = 1.0;
  }
  emxInit_real_T(&allIdxs, 2);
  coordinate_exchange_otf(
      m, n, N, weights, p, crit_mode_data, crit_mode_size, nvars, r1, ub,
      wp_combos, sp_combos, nodes, i, modelTerms->size[1], sigma2_fixed_data,
      sigma2_fixed_size, lambda_fixed_data, lambda_fixed_size, copulaType,
      is_glmm_approx, is_glmm_exact, is_copula_pcl, is_copula_pcl_godambe,
      is_indep_glm, modelTerms,
      fmax(1.0, fmin(1024.0, rt_roundd_snf(num_starts))), has_start,
      start_idx_vec, swap_moves, idxOpt_data, allIdxs, allCrits_data, &num_pts,
      &allCrits_size[0]);
  ub_data = allIdxs->data;
  emxFree_real_T(&r1);
  emxFree_real_T(&start_idx_vec);
  emxFree_real_T(&ub);
  *optimalCrit = computeCriterion_otf(
      idxOpt_data, m, n, N, weights, p, crit_mode_data, crit_mode_size,
      wp_combos, sp_combos, nodes, i, modelTerms->size[1], sigma2_fixed_data,
      sigma2_fixed_size, lambda_fixed_data, lambda_fixed_size, copulaType,
      is_glmm_approx, is_glmm_exact, is_copula_pcl, is_copula_pcl_godambe,
      is_indep_glm, modelTerms);
  emxFree_real_T(&weights);
  emxFree_real_T(&nodes);
  reconstruct_design(idxOpt_data, m, n, N, wp_combos, sp_combos, modelTerms,
                     modelTerms->size[1], optimalX);
  /*  Per-restart final designs and criteria (main.c writes them only */
  /*  when write_restarts = 1). allDesigns(:, :, k) is restart k's design. */
  lastBlockLength = optimalX->size[0];
  i = allDesigns->size[0] * allDesigns->size[1] * allDesigns->size[2];
  allDesigns->size[0] = optimalX->size[0];
  b_n = optimalX->size[1];
  allDesigns->size[1] = optimalX->size[1];
  i1 = allIdxs->size[1];
  allDesigns->size[2] = allIdxs->size[1];
  emxEnsureCapacity_real_T(allDesigns, i);
  weights_data = allDesigns->data;
  nr_q = optimalX->size[0] * optimalX->size[1] * allIdxs->size[1];
  for (i = 0; i < nr_q; i++) {
    weights_data[i] = 0.0;
  }
  nblocks = allIdxs->size[0];
  emxInit_real_T(&r2, 2);
  for (k = 0; k < i1; k++) {
    for (i = 0; i < nblocks; i++) {
      idxOpt_data[i] = ub_data[i + allIdxs->size[0] * k];
    }
    reconstruct_design(idxOpt_data, m, n, N, wp_combos, sp_combos, modelTerms,
                       modelTerms->size[1], r2);
    nodes_data = r2->data;
    for (i = 0; i < b_n; i++) {
      for (ib = 0; ib < lastBlockLength; ib++) {
        weights_data[(ib + allDesigns->size[0] * i) +
                     allDesigns->size[0] * allDesigns->size[1] * k] =
            nodes_data[ib + lastBlockLength * i];
      }
    }
  }
  emxFree_real_T(&r2);
  emxFree_real_T(&allIdxs);
  emxFree_real_T(&sp_combos);
  emxFree_real_T(&wp_combos);
}

/*
 * File trailer for DesignWizardVn_App_GapPrimary.c
 *
 * [EOF]
 */
