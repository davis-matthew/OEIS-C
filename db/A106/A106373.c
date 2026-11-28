/*
 * A106373  Primitive exponents of the Weyl group W(E_6).
 * https://oeis.org/A106373
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = 2*A005556(n) + 1, where A005556 = exponents of W(E6) =
 *            1,4,5,7,8,11
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned e6_primitive_exps[6] = {1, 4, 5, 7, 8, 11};

seq_t a(idx_t n)
{
    if (n < 1 || n > 6) return (seq_t)0;
    return (seq_t)(2 * e6_primitive_exps[n - 1] + 1);
}
