/*
 * A034638  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 56.
 * https://oeis.org/A034638
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = t^28 - 168*t^22*d + 7560*t^16*d^2 - 77280*t^10*d^3 +
 *            47880*t^4*d^4, t = g.f. of A004016, d = g.f. of A007332
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 6, u64 n <= 14, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A034638_mul(const seq_t *x, const seq_t *y, idx_t N) {
    seq_t *r = mem_new(seq_t, (size_t)(N + 1));
    for (idx_t i = 0; i <= N; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += x[j] * y[i - j];
        r[i] = s;
    }
    return r;
}

static seq_t *A034638_cache = NULL;
static idx_t A034638_len = 0; /* number of valid entries */

static void A034638_build(idx_t N) {
    idx_t L = N + 1;
    /* t = A004016 */
    seq_t *t = mem_new(seq_t, (size_t)L);
    {
        long long *cnt = (long long *)calloc((size_t)L, sizeof(long long));
        for (idx_t d = 1; d <= N; d++) {
            long long c = (d % 3 == 1) ? 1 : ((d % 3 == 2) ? -1 : 0);
            if (c == 0) continue;
            for (idx_t m = d; m <= N; m += d) cnt[m] += c;
        }
        t[0] = 1;
        for (idx_t m = 1; m <= N; m++) t[m] = (seq_t)6 * (seq_t)cnt[m];
        free(cnt);
    }
    /* h = P(x)^3 P(x^3)^3 */
    seq_t *h = mem_new(seq_t, (size_t)L);
    for (idx_t j = 0; j * (j + 1) / 2 <= N; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) <= N; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(2 * j + 1);
            v *= (seq_t)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    seq_t *d = mem_new(seq_t, (size_t)L);
    for (idx_t i = 1; i <= N; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i - 1; j++) s += h[j] * h[i - 1 - j];
        d[i] = s;
    }
    mem_free(h);

    seq_t *t2 = A034638_mul(t, t, N);
    seq_t *t4 = A034638_mul(t2, t2, N);
    seq_t *t6 = A034638_mul(t4, t2, N);
    seq_t *t10 = A034638_mul(t6, t4, N);
    seq_t *t16 = A034638_mul(t10, t6, N);
    seq_t *t22 = A034638_mul(t16, t6, N);
    seq_t *t28 = A034638_mul(t22, t6, N);
    seq_t *d2 = A034638_mul(d, d, N);
    seq_t *d3 = A034638_mul(d2, d, N);
    seq_t *d4 = A034638_mul(d2, d2, N);
    seq_t *p1 = A034638_mul(t22, d, N);
    seq_t *p2 = A034638_mul(t16, d2, N);
    seq_t *p3 = A034638_mul(t10, d3, N);
    seq_t *p4 = A034638_mul(t4, d4, N);

    seq_t *res = mem_new(seq_t, (size_t)L);
    for (idx_t i = 0; i <= N; i++) {
        seq_t v = t28[i];
        v -= (seq_t)168 * p1[i];
        v += (seq_t)7560 * p2[i];
        v -= (seq_t)77280 * p3[i];
        v += (seq_t)47880 * p4[i];
        res[i] = v;
    }

    mem_free(t); mem_free(d); mem_free(t2); mem_free(t4); mem_free(t6);
    mem_free(t10); mem_free(t16); mem_free(t22); mem_free(t28);
    mem_free(d2); mem_free(d3); mem_free(d4);
    mem_free(p1); mem_free(p2); mem_free(p3); mem_free(p4);

    if (A034638_cache != NULL) mem_free(A034638_cache);
    A034638_cache = res;
    A034638_len = L;
}

seq_t a(idx_t n) {
    if (n >= A034638_len) {
        idx_t N = n;
        if (N < 2 * A034638_len) N = 2 * A034638_len;
        if (N < 64) N = 64;
        A034638_build(N);
    }
    return A034638_cache[n];
}
