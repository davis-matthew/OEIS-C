/*
 * A319554  Expansion of 1/theta_4(q)^12 in powers of q = exp(Pi i t).
 * https://oeis.org/A319554
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = 1/theta_4(q)^12, theta_4(q) = Sum_{k} (-1)^k q^(k^2). *
 *            Arbitrary precision: n*a(n) = Sum_{j>=1, j^2<=n}
 *            2*(-1)^(j+1)*(11*j^2+n)*a(n-j^2), a(0) = 1. * Fixed width
 *            (division-free, exact mod 2^w): a(n) = -Sum_{k=1..n}
 *            T(k)*a(n-k), a(0) = 1, * where T = theta_4^12
 * Range:     u8 n <= 1, u16 n <= 4, u32 n <= 11, u64 n <= 33, u128 n <= 105,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A319554_is_fixed_width(void) {
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0) return true;
    }
    return false;
}

/* fixed-width path */
static seq_t *A319554_T = NULL;
static seq_t *A319554_FG = NULL;
static idx_t A319554_fcap = 0;
static idx_t A319554_fcnt = 0;

static void A319554_fw_ensure(idx_t n) {
    if (n >= A319554_fcap) {
        idx_t nc = A319554_fcap ? A319554_fcap : 64;
        while (nc <= n) nc *= 2;
        seq_t *T = mem_new(seq_t, (size_t)nc);
        seq_t *U = mem_new(seq_t, (size_t)nc);
        seq_t *G = mem_new(seq_t, (size_t)nc);
        idx_t i, j;
        int r;
        for (i = 0; i < nc; i++) { T[i] = 0; G[i] = 0; }
        T[0] = 1;
        for (r = 0; r < 12; r++) {
            for (i = 0; i < nc; i++) U[i] = T[i];
            for (j = 1; j * j < nc; j++) {
                idx_t jj = j * j;
                for (i = jj; i < nc; i++) {
                    seq_t t = T[i - jj];
                    if (j & 1) { U[i] -= t; U[i] -= t; }
                    else { U[i] += t; U[i] += t; }
                }
            }
            for (i = 0; i < nc; i++) T[i] = U[i];
        }
        mem_free(U);
        for (i = 0; i < A319554_fcnt; i++) G[i] = A319554_FG[i];
        if (A319554_T) mem_free(A319554_T);
        if (A319554_FG) mem_free(A319554_FG);
        A319554_T = T;
        A319554_FG = G;
        A319554_fcap = nc;
        if (A319554_fcnt == 0) { A319554_FG[0] = 1; A319554_fcnt = 1; }
    }
    while (A319554_fcnt <= n) {
        idx_t m = A319554_fcnt, k;
        seq_t s = 0;
        for (k = 1; k <= m; k++) s += A319554_T[k] * A319554_FG[m - k];
        A319554_FG[m] = (seq_t)0 - s;
        A319554_fcnt++;
    }
}

/* arbitrary-precision path */
static seq_t *A319554_G = NULL;
static idx_t A319554_cap = 0;
static idx_t A319554_cnt = 0;

seq_t a(idx_t n) {
    if (A319554_is_fixed_width()) {
        A319554_fw_ensure(n);
        return A319554_FG[n];
    }
    if (A319554_G == NULL) {
        A319554_cap = 64;
        A319554_G = mem_new(seq_t, (size_t)A319554_cap);
        A319554_G[0] = 1;
        A319554_cnt = 1;
    }
    if (n >= A319554_cap) {
        idx_t nc = A319554_cap;
        while (nc <= n) nc *= 2;
        seq_t *p = mem_new(seq_t, (size_t)nc);
        for (idx_t i = 0; i < A319554_cnt; i++) p[i] = A319554_G[i];
        mem_free(A319554_G);
        A319554_G = p;
        A319554_cap = nc;
    }
    while (A319554_cnt <= n) {
        idx_t m = A319554_cnt;
        seq_t s = 0;
        for (idx_t j = 1; j * j <= m; j++) {
            idx_t jj = j * j;
            seq_t t = A319554_G[m - jj] * (seq_t)(2 * (11 * jj + m));
            if (j & 1) s += t; else s -= t;
        }
        A319554_G[m] = s / (seq_t)m;
        A319554_cnt++;
    }
    return A319554_G[n];
}
