/*
 * A276074  A276076-polynomials evaluated at X=2 over the field GF(2): a(n) =
 *          A248663(A276076(n)).
 * https://oeis.org/A276074
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A248663(A276076(n)); with n = Sum d_i*i! (factorial
 *            base), a(n) = Sum_{i: d_i odd} 2^(i-1)
 * Range:     u8 n <= 5039, u16 n <= 5039, u32 n <= 5039, u64 n <= 5039,
 *            u128 n <= 5039, big any n
 * Validated: full, pass, 5040 terms through n = 5039 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t result = 0;
    idx_t m = n;
    unsigned i = 2;
    while (m > 0) {
        idx_t d = m % i;
        m /= i;
        if (d & 1)
            result ^= ((seq_t)1 << (i - 2));
        i++;
    }
    return result;
}
