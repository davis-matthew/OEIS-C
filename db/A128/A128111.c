/*
 * A128111  Expansion of q^(-1) * (phi(q) / phi(q^9) - 1) / 2 in powers of q^3
 *          where phi() is a Ramanujan theta function.
 * https://oeis.org/A128111
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   (phi(q)/phi(q^9) - 1)/2 = (Sum_{k>=1} q^(k^2) - Sum_{k>=1} q^(9k^2)) / phi(q^9);
 *            a(n) = its coefficient of q^(3n+1)
 * Range:     i8 n <= 26, i16 n <= 77, i32 n <= 251, i64 n <= 860,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* the halving is done on the numerator (exactly), and the division by
   phi(q^9) = 1 + 2 Sum q^(9k^2) is a power series division by a series with
   constant term 1: products and sums only, exact mod 2^w */
static seq_t *S = NULL;
static uint64_t L = 0;

seq_t a(idx_t n)
{
    uint64_t need = 3 * (uint64_t)n + 1;
    if (need >= L) {
        uint64_t NL = L ? 2 * L : 1024;
        while (NL <= need) NL *= 2;
        mem_free(S);
        S = mem_new(seq_t, NL);
        for (uint64_t k = 1; k * k < NL; k++) S[k * k] += 1;
        for (uint64_t k = 1; 9 * k * k < NL; k++) S[9 * k * k] -= 1;
        for (uint64_t i = 1; i < NL; i++)          /* S /= phi(q^9) in place */
            for (uint64_t k = 1; 9 * k * k <= i; k++) S[i] -= (seq_t)2 * S[i - 9 * k * k];
        L = NL;
    }
    return S[need];
}
