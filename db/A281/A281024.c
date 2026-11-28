/*
 * A281024  Partial products of A067392; a(1) = 1.
 * https://oeis.org/A281024
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n) = Product_{i=2..n} A067392(i), where A067392(i) =
 *            i*(i+1)/2 - i*phi(i)/2
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 17, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_u64.h"

static seq_t A067392_a(idx_t n)
{
    if (n <= 1) return 0;
    uint64_t nu = (uint64_t)n;
    seq_t t = (seq_t)(nu + 1 - totient_u64(nu));
    return ((seq_t)nu * t) / 2;
}

seq_t a(idx_t n)
{
    seq_t r = 1;
    for (idx_t i = 2; i <= n; i++)
        r *= A067392_a(i);
    return r;
}
