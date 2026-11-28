/*
 * A175811  A007318-deficient numbers.
 * https://oeis.org/A175811
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   sieve search: m is a term iff sum_{d|m, d<m} A007318(d) <
 *            A007318(m), where A007318(i) is the i-th entry of Pascal's
 *            triangle read by rows (offset 0); Pascal entries and divisor
 *            sums are kept as exact multi-limb integers
 * Range:     u8 n <= 183, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A175811_terms = NULL;
static size_t A175811_cnt = 0;
static uint64_t A175811_limit = 0;

static void A175811_add(uint32_t *dst, const uint32_t *x, const uint32_t *y, int L) {
    uint64_t c = 0;
    for (int i = 0; i < L; i++) {
        c += (uint64_t)x[i] + (uint64_t)y[i];
        dst[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void A175811_acc(uint32_t *dst, const uint32_t *x, int L) {
    uint64_t c = 0;
    for (int i = 0; i < L; i++) {
        c += (uint64_t)dst[i] + (uint64_t)x[i];
        dst[i] = (uint32_t)c;
        c >>= 32;
    }
}

static bool A175811_less(const uint32_t *x, const uint32_t *y, int L) {
    for (int i = L - 1; i >= 0; i--) {
        if (x[i] != y[i])
            return x[i] < y[i];
    }
    return false;
}

static void A175811_build(uint64_t M) {
    /* row R containing triangle index M-1 */
    uint64_t R = 0;
    while ((R + 1) * (R + 2) / 2 <= M - 1)
        R++;
    uint64_t E = (R + 1) * (R + 2) / 2;
    int L = (int)(R / 32 + 2);

    uint32_t *tri = (uint32_t *)calloc((size_t)(E * (uint64_t)L), sizeof(uint32_t));
    uint32_t *S = (uint32_t *)calloc((size_t)(M * (uint64_t)L), sizeof(uint32_t));

    tri[0] = 1;
    for (uint64_t r = 1; r <= R; r++) {
        uint64_t base = r * (r + 1) / 2;
        uint64_t pbase = (r - 1) * r / 2;
        tri[base * L] = 1;
        tri[(base + r) * L] = 1;
        for (uint64_t k = 1; k < r; k++)
            A175811_add(tri + (base + k) * L, tri + (pbase + k - 1) * L,
                        tri + (pbase + k) * L, L);
    }

    for (uint64_t d = 1; d < M; d++)
        for (uint64_t m = 2 * d; m < M; m += d)
            A175811_acc(S + m * L, tri + d * L, L);

    free(A175811_terms);
    A175811_terms = (uint64_t *)malloc((size_t)M * sizeof(uint64_t));
    A175811_cnt = 0;
    for (uint64_t m = 1; m < M; m++) {
        if (A175811_less(S + m * L, tri + m * L, L))
            A175811_terms[A175811_cnt++] = m;
    }
    A175811_limit = M;

    free(tri);
    free(S);
}

seq_t a(idx_t n) {
    if (n < 1)
        return 0;
    uint64_t M = A175811_limit ? A175811_limit : 1024;
    while (A175811_cnt < n) {
        if (A175811_limit >= M)
            M *= 2;
        A175811_build(M);
    }
    return (seq_t)A175811_terms[n - 1];
}
