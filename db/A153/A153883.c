/*
 * A153883  a(n) = A153880(n)/2.
 * https://oeis.org/A153883
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A153880(n)/2 = Sum_{i>=1} d_i*(i+1)!/2, where d_i are the
 *            digits of n in factorial base (d_i < i+1, i-th digit weighted by
 *            i!)
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t result = 0;
    seq_t fac = 1;          /* (i+1)!/2 for i = 1 */
    idx_t i = 1;

    while (n > 0)
    {
        idx_t d = n % (i + 1);
        result += (seq_t)d * fac;
        n = (n - d) / (i + 1);
        fac *= (seq_t)(i + 2);
        ++i;
    }

    return result;
}
