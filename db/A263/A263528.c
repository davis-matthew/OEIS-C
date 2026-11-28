/*
 * A263528  Expansion of (psi(x) * psi(x^3) / f(-x^3)^2)^2 in powers of x
 *          where psi(), f() are Ramanujan theta functions.
 * https://oeis.org/A263528
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   Euler transform of the period-6 sequence [2, -2, 8, -2, 2, 0]
 * Range:     u8 n <= 11, u16 n <= 29, u32 n <= 89, u64 n <= 297,
 *            u128 n <= 1058, big any n
 * Validated: full, pass, 2501 terms through n = 2500 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Euler transform: products (1 - q^k)^(-c(k)) by running sums / differences (exact mod 2^w) */
static seq_t *S = NULL;
static uint64_t L = 0;

seq_t a(idx_t n)
{
    static const int c[6] = {0, 2, -2, 8, -2, 2};   /* c(k) by k mod 6 */
    uint64_t Nn = (uint64_t)n;
    if (Nn >= L) {
        uint64_t NL = L ? 2 * L : 1024;
        while (NL <= Nn) NL *= 2;
        mem_free(S);
        S = mem_new(seq_t, NL);
        S[0] = 1;
        for (uint64_t k = 1; k < NL; k++) {
            int e = c[k % 6];
            for (int t = 0; t < e; t++) for (uint64_t i = k; i < NL; i++) S[i] += S[i - k];
            for (int t = 0; t < -e; t++) for (uint64_t i = NL - 1; i >= k; i--) S[i] -= S[i - k];
        }
        L = NL;
    }
    return S[Nn];
}
