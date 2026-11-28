/*
 * A034648  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 76.
 * https://oeis.org/A034648
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t^38 - 228*t^32*d + 17100*t^26*d^2 -
 *            474240*t^20*d^3 + 3956940*t^14*d^4 - 5228496*t^8*d^5 -
 *            7967232*t^2*d^6 ), t = sum A004016(k) x^k, d = sum A007332(k)
 *            x^k (truncated power series arithmetic)
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 7, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A034648_cache = NULL;
static idx_t A034648_len = 0;

static seq_t *A034648_vec(idx_t L) {
    return mem_new(seq_t, (size_t)L);
}

static seq_t *A034648_mul(const seq_t *a, const seq_t *b, idx_t L) {
    seq_t *r = A034648_vec(L);
    for (idx_t i = 0; i < L; i++) {
        if (a[i] == 0) continue;
        for (idx_t j = 0; i + j < L; j++) {
            r[i + j] += a[i] * b[j];
        }
    }
    return r;
}

static void A034648_build(idx_t L) {
    /* t = A004016 */
    seq_t *t = A034648_vec(L);
    t[0] = 1;
    {
        long long *s = (long long *)malloc(sizeof(long long) * (size_t)L);
        for (idx_t i = 0; i < L; i++) s[i] = 0;
        for (idx_t d = 1; d < L; d++) {
            long long c = (d % 3 == 1) ? 1 : ((d % 3 == 2) ? -1 : 0);
            if (c == 0) continue;
            for (idx_t m = d; m < L; m += d) s[m] += c;
        }
        for (idx_t i = 1; i < L; i++) t[i] = (seq_t)6 * (seq_t)s[i];
        free(s);
    }
    /* d = A007332 */
    seq_t *h = A034648_vec(L);
    for (idx_t j = 0; j * (j + 1) / 2 < L; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(2 * j + 1);
            v *= (seq_t)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v; else h[m] += v;
        }
    }
    seq_t *d = A034648_vec(L);
    for (idx_t i = 0; i + 1 < L; i++) {
        if (h[i] == 0) continue;
        for (idx_t j = 0; i + j + 1 < L; j++) {
            d[i + j + 1] += h[i] * h[j];
        }
    }
    mem_free(h);

    seq_t *t2 = A034648_mul(t, t, L);
    seq_t *t4 = A034648_mul(t2, t2, L);
    seq_t *T = A034648_mul(t4, t2, L);

    static const long long coef[7] = {1, 228, 17100, 474240, 3956940, 5228496, 7967232};
    /* signs: +, -, +, -, +, -, - */
    static const int neg[7] = {0, 1, 0, 1, 0, 1, 1};

    seq_t *S = A034648_vec(L);
    S[0] = 1;
    seq_t *dp = A034648_vec(L);
    dp[0] = 1;
    for (int j = 1; j <= 6; j++) {
        seq_t *nd = A034648_mul(dp, d, L);
        mem_free(dp);
        dp = nd;
        seq_t *nS = A034648_mul(S, T, L);
        mem_free(S);
        S = nS;
        seq_t c = (seq_t)coef[j];
        for (idx_t i = 0; i < L; i++) {
            seq_t v = c * dp[i];
            if (neg[j]) S[i] -= v; else S[i] += v;
        }
    }
    seq_t *R = A034648_mul(S, t2, L);

    mem_free(t); mem_free(d); mem_free(t2); mem_free(t4);
    mem_free(T); mem_free(S); mem_free(dp);
    if (A034648_cache != NULL) mem_free(A034648_cache);
    A034648_cache = R;
    A034648_len = L;
}

seq_t a(idx_t n) {
    if (n >= A034648_len) {
        idx_t L = n + 1;
        if (L < 2 * A034648_len) L = 2 * A034648_len;
        if (L < 32) L = 32;
        A034648_build(L);
    }
    return A034648_cache[n];
}
