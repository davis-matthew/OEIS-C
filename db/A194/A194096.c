/*
 * A194096  Where record values occur in A056595.
 * https://oeis.org/A194096
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(1) = 1, and a(n) is the least m with A056595(m) >
 *            A056595(a(n-1)). The search is branch-and-bound over numbers
 *            with nonincreasing prime exponents (A025487). It uses log-size
 *            bounds and an exact big-integer tie-break, and builds a(n)
 *            exactly from its exponent vector
 * Range:     u8 n <= 10, u16 n <= 31, u32 n <= 90, u64 n <= 248,
 *            u128 n <= 602, big any n
 * Validated: full, pass, 655 terms through n = 655 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define S_NP 168
#define S_EPS 1e-9
#define S_NLAM 4
#define S_LIMBS 1024
#define S_CMAX 1000

typedef unsigned __int128 s_u128;

static int s_P[S_NP];
static double s_LP[S_NP];
static double s_LG[S_CMAX + 8];
static bool s_inited = false;

static int s_nrec = 0, s_caprec = 0;
static int *s_recexp = NULL;
static s_u128 *s_recf = NULL;

static s_u128 s_T;
static double s_lbest;
static int s_bestexp[S_NP];
static int s_cur[S_NP];
static int s_J, s_C;
static double s_lam[S_NLAM];
static double *s_G[S_NLAM];

static uint32_t s_ba[S_LIMBS], s_bb[S_LIMBS];

static int s_build(const int *ex, uint32_t *d)
{
    int n = 1;
    d[0] = 1;
    for (int i = 0; i < S_NP; i++)
        for (int e = 0; e < ex[i]; e++) {
            uint64_t carry = 0;
            for (int k = 0; k < n; k++) {
                uint64_t t = (uint64_t)d[k] * (uint64_t)s_P[i] + carry;
                d[k] = (uint32_t)t;
                carry = t >> 32;
            }
            if (carry && n < S_LIMBS) d[n++] = (uint32_t)carry;
        }
    return n;
}

static int s_cmp(const int *x, const int *y)
{
    int nx = s_build(x, s_ba), ny = s_build(y, s_bb);
    if (nx != ny) return nx < ny ? -1 : 1;
    for (int k = nx - 1; k >= 0; k--)
        if (s_ba[k] != s_bb[k]) return s_ba[k] < s_bb[k] ? -1 : 1;
    return 0;
}

static s_u128 s_fval(const int *ex)
{
    s_u128 tau = 1, ts = 1;
    for (int i = 0; i < S_NP; i++) {
        tau *= (s_u128)(ex[i] + 1);
        ts *= (s_u128)(ex[i] / 2 + 1);
    }
    return tau - ts;
}

static double s_logv(const int *ex)
{
    double l = 0.0;
    for (int i = 0; i < S_NP; i++) l += (double)ex[i] * s_LP[i];
    return l;
}

static void s_try(const int *ex, double l)
{
    if (l < s_lbest - S_EPS || (l <= s_lbest + S_EPS && s_cmp(ex, s_bestexp) < 0)) {
        s_lbest = l;
        memcpy(s_bestexp, ex, sizeof(s_bestexp));
    }
}

static void s_consider(const int *ex)
{
    if (s_fval(ex) >= s_T) s_try(ex, s_logv(ex));
}

static void s_init(void)
{
    char comp[1000];
    memset(comp, 0, sizeof comp);
    int k = 0;
    for (int i = 2; i < 1000 && k < S_NP; i++) {
        if (comp[i]) continue;
        s_P[k] = i;
        s_LP[k] = log((double)i);
        k++;
        for (int j = i * i; j < 1000; j += i) comp[j] = 1;
    }
    s_LG[0] = 0.0;
    for (int i = 1; i < S_CMAX + 8; i++) s_LG[i] = log((double)i);
    for (int t = 0; t < S_NLAM; t++) s_G[t] = NULL;
    s_caprec = 64;
    s_recexp = (int *)malloc(sizeof(int) * S_NP * (size_t)s_caprec);
    s_recf = (s_u128 *)malloc(sizeof(s_u128) * (size_t)s_caprec);
    memset(s_recexp, 0, sizeof(int) * S_NP);
    s_recf[0] = 0;
    s_nrec = 1;
    s_inited = true;
}

static void s_dfs(int i, int maxe, double lm, double ltau, s_u128 tau, s_u128 ts)
{
    if (tau - ts >= s_T) {
        s_try(s_cur, lm);
        return;
    }
    if (i >= S_NP) return;
    double B = s_lbest + S_EPS - lm;
    if (B < s_LP[i]) return;
    {
        double need = log((double)(s_T + ts));
        int c = maxe < s_C ? maxe : s_C;
        int ii = i < s_J ? i : s_J;
        double bnd = 1e300;
        for (int t = 0; t < S_NLAM; t++) {
            double v = s_lam[t] * B + s_G[t][(size_t)ii * (size_t)(s_C + 1) + (size_t)c];
            if (v < bnd) bnd = v;
        }
        if (ltau + bnd < need - 1e-9) return;
    }
    double l = lm;
    for (int e = 1; e <= maxe; e++) {
        l += s_LP[i];
        if (l > s_lbest + S_EPS) break;
        s_cur[i] = e;
        s_dfs(i + 1, e, l, ltau + s_LG[e + 1],
              tau * (s_u128)(e + 1), ts * (s_u128)(e / 2 + 1));
    }
    s_cur[i] = 0;
}

static void s_next(void)
{
    const int *prev = s_recexp + (size_t)(s_nrec - 1) * S_NP;
    int tmp[S_NP];
    s_T = s_recf[s_nrec - 1] + 1;
    s_lbest = 1e300;

    int len = 0;
    while (len < S_NP && prev[len]) len++;
    memcpy(tmp, prev, sizeof tmp);
    if (len < S_NP) tmp[len]++;
    s_consider(tmp);
    for (int c = 2; c <= 64; c++) {
        memcpy(tmp, prev, sizeof tmp);
        int x = c;
        for (int i = 0; x > 1; i++)
            while (x % s_P[i] == 0) { x /= s_P[i]; tmp[i]++; }
        s_consider(tmp);
    }

    /* Lagrangian bound tables */
    int q = 0;
    for (int i = 0; i < S_NP; i++) if (s_bestexp[i]) q = i;
    double base = s_LG[2] / s_LP[q];
    static const double fac[S_NLAM] = {0.7, 1.0, 1.5, 3.0};
    for (int t = 0; t < S_NLAM; t++) s_lam[t] = base * fac[t];
    s_J = 0;
    while (s_J < S_NP && s_LG[2] > s_lam[0] * s_LP[s_J]) s_J++;
    s_C = (int)(s_lbest / s_LP[0]) + 2;
    if (s_C > S_CMAX) s_C = S_CMAX;
    size_t W = (size_t)(s_C + 1);
    for (int t = 0; t < S_NLAM; t++) {
        free(s_G[t]);
        s_G[t] = (double *)malloc(sizeof(double) * W * (size_t)(s_J + 1));
        double *G = s_G[t];
        for (int c = 0; c <= s_C; c++) G[(size_t)s_J * W + c] = 0.0;
        for (int j = s_J - 1; j >= 0; j--) {
            double mx = 0.0;
            for (int c = 0; c <= s_C; c++) {
                if (c >= 1) {
                    double v = s_LG[c + 1] - s_lam[t] * (double)c * s_LP[j];
                    if (v > mx) mx = v;
                }
                G[(size_t)j * W + c] = G[(size_t)(j + 1) * W + c] + mx;
            }
        }
    }

    memset(s_cur, 0, sizeof s_cur);
    s_dfs(0, s_C, 0.0, 0.0, 1, 1);

    if (s_nrec >= s_caprec) {
        s_caprec *= 2;
        s_recexp = (int *)realloc(s_recexp, sizeof(int) * S_NP * (size_t)s_caprec);
        s_recf = (s_u128 *)realloc(s_recf, sizeof(s_u128) * (size_t)s_caprec);
    }
    memcpy(s_recexp + (size_t)s_nrec * S_NP, s_bestexp, sizeof(int) * S_NP);
    s_recf[s_nrec] = s_fval(s_bestexp);
    s_nrec++;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (!s_inited) s_init();
    while ((idx_t)s_nrec < n) s_next();
    const int *ex = s_recexp + (size_t)(n - 1) * S_NP;
    seq_t r = 1;
    for (int i = 0; i < S_NP; i++)
        for (int e = 0; e < ex[i]; e++) r *= (seq_t)s_P[i];
    return r;
}
