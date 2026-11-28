/*
 * A127649  A127648 * A054523 as infinite lower triangular matrices.
 * https://oeis.org/A127649
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = n*A054523(n,k) = n*phi(n/k) if k divides n, else 0;
 *            a(n) is the flattened triangle read by rows
 * Range:     u8 n <= 92, u16 n <= 92, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 92 terms through n = 92 (2026-11-21)
 * Helpers:   isqrt, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt.h"
#include "../utils/totient.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    /* find row r: smallest r with r(r+1)/2 >= n */
    idx_t r = 2 * isqrt(n / 2);
    if (r < 1) r = 1;
    while (r > 1 && (r - 1) * r / 2 >= n) --r;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - (r - 1) * r / 2;
    if (r % k != 0) return 0;
    return (seq_t)r * totient(r / k);
}
