/*
 * A164614  Expansion of (chi(q) / chi^3(q^3))^2 in powers of q where chi() is
 *          a Ramanujan theta function.
 * https://oeis.org/A164614
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   Euler transform of the period-12 sequence [2,-2,-4,0,2,4,2,0,-4,-2,2,0]
 * Range:     i8 n <= 12, i16 n <= 39, i32 n <= 126, i64 n <= 429,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* products (1 - q^k)^(-c(k)) by running sums / differences: exact mod 2^w */
static seq_t *S = NULL;
static uint64_t L = 0;

seq_t a(idx_t n)
{
    static const int c[12] = {0, 2, -2, -4, 0, 2, 4, 2, 0, -4, -2, 2};   /* c(k) by k mod 12 */
    uint64_t Nn = (uint64_t)n;
    if (Nn >= L) {
        uint64_t NL = L ? 2 * L : 1024;
        while (NL <= Nn) NL *= 2;
        mem_free(S);
        S = mem_new(seq_t, NL);
        S[0] = 1;
        for (uint64_t k = 1; k < NL; k++) {
            int e = c[k % 12];
            for (int t = 0; t < e; t++) for (uint64_t i = k; i < NL; i++) S[i] += S[i - k];
            for (int t = 0; t < -e; t++) for (uint64_t i = NL - 1; i >= k; i--) S[i] -= S[i - k];
        }
        L = NL;
    }
    return S[Nn];
}
