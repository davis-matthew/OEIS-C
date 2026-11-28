/*
 * A029841  McKay-Thompson series of class 8E for the Monster group.
 * https://oeis.org/A029841
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy, nice
 * Formula:   Euler transform of the period-4 sequence [4, -8, 4, 0]:
 *            Prod_k (1 - q^k)^(-c(k)), c(k) = 4, -8, 4, 0 for k == 1, 2, 3, 0 (mod 4)
 * Range:     i8 n <= 12, i16 n <= 38, i32 n <= 134, i64 n <= 484,
 *            i128 n <= 1798, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Dividing by (1 - q^k) is a running sum with stride k and multiplying by it a
   difference, so the series is built with additions only (exact mod 2^w). */
static seq_t *S = NULL;
static uint64_t L = 0;

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N >= L) {
        uint64_t NL = L ? 2 * L : 1024;
        while (NL <= N) NL *= 2;
        mem_free(S);
        S = mem_new(seq_t, NL);
        S[0] = 1;
        for (uint64_t k = 1; k < NL; k++) {
            int e = (k % 4 == 2) ? -8 : (k % 4 == 0) ? 0 : 4;
            for (int t = 0; t < e; t++)
                for (uint64_t i = k; i < NL; i++) S[i] += S[i - k];
            for (int t = 0; t < -e; t++)
                for (uint64_t i = NL - 1; i >= k; i--) S[i] -= S[i - k];
        }
        L = NL;
    }
    return S[N];
}
