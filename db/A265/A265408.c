/*
 * A265408  Prime factorization representation of Spironacci polynomials: a(0)
 *          = 1, a(1) = 2, and for n > 1, a(n) = A003961(a(n-1)) *
 *          a(A265409(n)).
 * https://oeis.org/A265408
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1, a(1) = 2, a(n) = A003961(a(n-1)) * a(A265409(n)) for n
 *            >= 2. Computed on exponent vectors over prime indices (A003961 =
 *            shift of the vector)
 * Range:     u8 n <= 9, u16 n <= 11, u32 n <= 14, u64 n <= 19, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t L = (size_t)n + 3;
    size_t N = (size_t)n + 1;
    uint32_t *e = (uint32_t *)calloc(N * L, sizeof(uint32_t));
    uint64_t *pr = (uint64_t *)malloc(L * sizeof(uint64_t));
    size_t pc = 0;
    for (uint64_t c = 2; pc < L; c++) {
        int ok = 1;
        for (size_t i = 0; i < pc && pr[i] * pr[i] <= c; i++)
            if (c % pr[i] == 0) { ok = 0; break; }
        if (ok) pr[pc++] = c;
    }
    e[1 * L + 0] = 1;
    /* A265409 incremental state */
    uint64_t k = 6;
    uint64_t nq = (k * k) / 4;
    int prev = 0;
    uint64_t cnt = 0;
    for (size_t j = 2; j <= (size_t)n; j++) {
        uint64_t q = 0;
        if (j >= 8) {
            int cur = ((uint64_t)j == nq);
            if (cur) { ++k; nq = (k * k) / 4; }
            if (!cur && !prev) ++cnt;
            prev = cur;
            q = cnt;
        }
        uint32_t *dst = e + j * L;
        uint32_t *src = e + (j - 1) * L;
        uint32_t *oth = e + (size_t)q * L;
        for (size_t i = 0; i + 1 < L; i++) dst[i + 1] = src[i];
        for (size_t i = 0; i < L; i++) dst[i] += oth[i];
    }
    seq_t res = 1;
    uint32_t *f = e + (size_t)n * L;
    for (size_t i = 0; i < L; i++) {
        for (uint32_t t = 0; t < f[i]; t++) res *= (seq_t)pr[i];
    }
    free(e);
    free(pr);
    return res;
}
