/*
 * A034627  Theta series of extremal 3-modular even lattice in dimension 34.
 * https://oeis.org/A034627
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t(x)^17 - 102*t(x)^11*d(x) + 1224*t(x)^5*d(x)^2
 *            ), t = A004016 g.f. (a(0)=1, a(n)=6*Sum_{d|n} Kronecker(-3,d)),
 *            d = A007332 g.f. (a(0)=0, d = x*(P(x)^3*P(x^3)^3)^2,
 *            P(x)=Prod(1-x^k))
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A034627_cache = NULL;
static idx_t A034627_len = 0;

static seq_t *A034627_mul(const seq_t *a, const seq_t *b, idx_t L) {
    seq_t *r = mem_new(seq_t, (size_t)L);
    for (idx_t i = 0; i < L; i++) {
        seq_t ai = a[i];
        for (idx_t j = 0; i + j < L; j++) {
            r[i + j] += ai * b[j];
        }
    }
    return r;
}

static void A034627_build(idx_t L) {
    long long *tt = (long long *)calloc((size_t)L, sizeof(long long));
    long long *h = (long long *)calloc((size_t)L, sizeof(long long));
    seq_t *t = mem_new(seq_t, (size_t)L);
    seq_t *d = mem_new(seq_t, (size_t)L);

    /* t: theta series of A2 */
    for (idx_t k = 1; k < L; k++) {
        long long c = (k % 3 == 1) ? 1 : ((k % 3 == 2) ? -1 : 0);
        if (c == 0) continue;
        for (idx_t m = k; m < L; m += k) tt[m] += c;
    }
    t[0] = 1;
    for (idx_t m = 1; m < L; m++) t[m] = (seq_t)(6 * tt[m]);

    /* h = P(x)^3 P(x^3)^3 */
    for (idx_t j = 0; j * (j + 1) / 2 < L; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            long long v = (long long)(2 * j + 1) * (long long)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v; else h[m] += v;
        }
    }
    d[0] = 0;
    for (idx_t n = 1; n < L; n++) {
        long long s = 0;
        idx_t m = n - 1;
        for (idx_t i = 0; i <= m; i++) s += h[i] * h[m - i];
        d[n] = (seq_t)s;
    }

    seq_t *t2 = A034627_mul(t, t, L);
    seq_t *t4 = A034627_mul(t2, t2, L);
    seq_t *t5 = A034627_mul(t4, t, L);
    seq_t *t6 = A034627_mul(t5, t, L);
    seq_t *t11 = A034627_mul(t6, t5, L);
    seq_t *t17 = A034627_mul(t11, t6, L);
    seq_t *d2 = A034627_mul(d, d, L);
    seq_t *A = A034627_mul(t11, d, L);
    seq_t *B = A034627_mul(t5, d2, L);

    seq_t *res = mem_new(seq_t, (size_t)L);
    for (idx_t i = 0; i < L; i++) {
        seq_t pos = t17[i] + B[i] * 1224;
        seq_t neg = A[i] * 102;
        res[i] = pos - neg;
    }

    mem_free(t); mem_free(d); mem_free(t2); mem_free(t4); mem_free(t5);
    mem_free(t6); mem_free(t11); mem_free(t17); mem_free(d2);
    mem_free(A); mem_free(B);
    free(tt); free(h);

    if (A034627_cache != NULL) mem_free(A034627_cache);
    A034627_cache = res;
    A034627_len = L;
}

seq_t a(idx_t n) {
    if (n >= A034627_len) {
        idx_t L = n + 1;
        if (L < 2 * A034627_len) L = 2 * A034627_len;
        if (L < 32) L = 32;
        A034627_build(L);
    }
    return A034627_cache[n];
}
