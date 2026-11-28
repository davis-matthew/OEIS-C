/*
 * A194095  Record values in A056595.
 * https://oeis.org/A194095
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = record values of A056595(m) = tau(m) - tau(prod
 *            p^floor(e/2)). Search: each next record is found by a
 *            branch-and-bound over exponent vectors (non-increasing exponents
 *            on 2,3,5,...). It finds the smallest m > previous record
 *            position with A056595(m) > previous record value, pruning with a
 *            L...
 * Range:     u8 n <= 44, u16 n <= 204, u32 n <= 655, u64 n <= 655,
 *            u128 n <= 655, big any n
 * Validated: full, pass, 655 terms through n = 655 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

typedef unsigned __int128 rc_u128;

#define RC_K 400
#define RC_NL 120
#define RC_EPS 1e-9
#define RC_BW 1200

static int rc_pr[RC_K];
static double rc_lp[RC_K];
static double rc_lam[RC_NL];
static int rc_nl = 0;
static double rc_C[RC_K + 1][RC_NL];
static bool rc_inited = false;

static rc_u128 *rc_rec = 0;
static size_t rc_nrec = 0, rc_cap = 0;

static int rc_P[RC_K];
static int rc_Plen = 0;
static double rc_lP = 0.0;
static rc_u128 rc_v = 0;
static double rc_logv1 = 0.0;

static int rc_M[RC_K];
static int rc_Mlen = 0;
static double rc_lM = 0.0;
static rc_u128 rc_Mval = 0;

static int rc_cur[RC_K];

static uint32_t rc_bufA[RC_BW], rc_bufB[RC_BW];

static void rc_init(void)
{
    int cnt = 0;
    for (int c = 2; cnt < RC_K; c++) {
        bool pr = true;
        for (int d = 2; d * d <= c; d++)
            if (c % d == 0) { pr = false; break; }
        if (pr) { rc_pr[cnt] = c; rc_lp[cnt] = log((double)c); cnt++; }
    }
    double lam = log(2.0) / rc_lp[RC_K - 1] * 1.0001;
    rc_nl = 0;
    while (lam <= 3.0 && rc_nl < RC_NL) {
        rc_lam[rc_nl++] = lam;
        lam *= 1.04;
    }
    for (int i = 0; i < rc_nl; i++) rc_C[RC_K][i] = 0.0;
    for (int k = RC_K - 1; k >= 0; k--) {
        for (int i = 0; i < rc_nl; i++) {
            double best = 0.0, prev = 0.0;
            for (int e = 1;; e++) {
                double val = log((double)(e + 1)) - rc_lam[i] * e * rc_lp[k];
                if (val > best) best = val;
                if (val < prev) break;
                prev = val;
            }
            rc_C[k][i] = rc_C[k + 1][i] + best;
        }
    }
    rc_inited = true;
}

static double rc_bound(int k, double rem)
{
    double b = 1e300;
    for (int i = 0; i < rc_nl; i++) {
        double t = rc_lam[i] * rem + rc_C[k][i];
        if (t < b) b = t;
    }
    return b;
}

static int rc_big(const int *e, int len, uint32_t *w)
{
    int n = 1;
    w[0] = 1;
    for (int i = 0; i < len; i++) {
        for (int t = 0; t < e[i]; t++) {
            uint64_t carry = 0;
            for (int j = 0; j < n; j++) {
                uint64_t x = (uint64_t)w[j] * (uint64_t)rc_pr[i] + carry;
                w[j] = (uint32_t)x;
                carry = x >> 32;
            }
            if (carry && n < RC_BW) w[n++] = (uint32_t)carry;
        }
    }
    return n;
}

static int rc_cmp_exact(const int *a, int la, const int *b, int lb)
{
    int na = rc_big(a, la, rc_bufA);
    int nb = rc_big(b, lb, rc_bufB);
    if (na != nb) return na < nb ? -1 : 1;
    for (int j = na - 1; j >= 0; j--)
        if (rc_bufA[j] != rc_bufB[j]) return rc_bufA[j] < rc_bufB[j] ? -1 : 1;
    return 0;
}

static void rc_dfs(int k, int emax, double lx, double lT, rc_u128 T, rc_u128 H)
{
    rc_u128 f = T - H;
    if (f > rc_v) {
        bool gtP = (lx > rc_lP + RC_EPS) ||
                   (lx > rc_lP - RC_EPS && rc_cmp_exact(rc_cur, k, rc_P, rc_Plen) > 0);
        if (gtP) {
            bool ltM = (lx < rc_lM - RC_EPS) ||
                       (lx < rc_lM + RC_EPS && rc_cmp_exact(rc_cur, k, rc_M, rc_Mlen) < 0);
            if (ltM) {
                for (int i = 0; i < k; i++) rc_M[i] = rc_cur[i];
                rc_Mlen = k;
                rc_lM = lx;
                rc_Mval = f;
            }
        }
        return; /* all descendants are larger than this candidate */
    }
    if (k >= RC_K - 1) return;
    double l = lx;
    for (int e = 1; e <= emax; e++) {
        l += rc_lp[k];
        if (l > rc_lM + RC_EPS) break;
        double lT2 = lT + log((double)(e + 1));
        double rem = rc_lM - l;
        if (rem < 0) rem = 0;
        if (lT2 + rc_bound(k + 1, rem) < rc_logv1 - RC_EPS) continue;
        rc_cur[k] = e;
        rc_dfs(k + 1, e, l, lT2, T * (rc_u128)(e + 1), H * (rc_u128)(e / 2 + 1));
    }
}

static void rc_push(rc_u128 v)
{
    if (rc_nrec == rc_cap) {
        size_t nc = rc_cap ? rc_cap * 2 : 256;
        rc_u128 *nr = (rc_u128 *)malloc(nc * sizeof(rc_u128));
        for (size_t i = 0; i < rc_nrec; i++) nr[i] = rc_rec[i];
        if (rc_rec) free(rc_rec);
        rc_rec = nr;
        rc_cap = nc;
    }
    rc_rec[rc_nrec++] = v;
}

static void rc_next(void)
{
    rc_u128 T = 1, H = 1;
    for (int i = 0; i < rc_Plen; i++) {
        T *= (rc_u128)(rc_P[i] + 1);
        H *= (rc_u128)(rc_P[i] / 2 + 1);
    }
    rc_v = T - H;
    rc_logv1 = log((double)(rc_v + 1));

    /* initial incumbent: P * (next prime), value 2T - H > T - H */
    for (int i = 0; i < rc_Plen; i++) rc_M[i] = rc_P[i];
    rc_M[rc_Plen] = 1;
    rc_Mlen = rc_Plen + 1;
    rc_lM = rc_lP + rc_lp[rc_Plen];
    rc_Mval = 2 * T - H;

    rc_dfs(0, 1 << 30, 0.0, 0.0, (rc_u128)1, (rc_u128)1);

    rc_push(rc_Mval);
    for (int i = 0; i < rc_Mlen; i++) rc_P[i] = rc_M[i];
    rc_Plen = rc_Mlen;
    rc_lP = rc_lM;
}

static seq_t rc_to_seq(rc_u128 x)
{
    seq_t r = 0;
    for (int i = 3; i >= 0; i--) {
        uint32_t chunk = (uint32_t)(x >> (32 * i));
        r <<= 16;
        r <<= 16;
        r += (seq_t)chunk;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!rc_inited) rc_init();
    if (rc_nrec == 0) {
        rc_Plen = 0;
        rc_lP = 0.0;
        rc_push((rc_u128)0); /* a(1) = A056595(1) = 0 */
    }
    while (rc_nrec < (size_t)n) rc_next();
    return rc_to_seq(rc_rec[(size_t)n - 1]);
}
