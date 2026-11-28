/*
 * A127779  Triangle read by rows: A004736 * A127773.
 * https://oeis.org/A127779
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(m,k) = (m-k+1)*k*(k+1)/2 for 1<=k<=m, read by rows; a(n) =
 *            T(m,k) with m = floor((1+sqrt(8n-7))/2), k = n - m(m-1)/2
 * Range:     u8 n <= 45, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt.h"

seq_t a(idx_t n)
{
    idx_t s = isqrt((idx_t)(8 * n - 7));
    idx_t m = (s + 1) / 2;
    /* safety adjustment */
    while (m * (m - 1) / 2 >= n) m--;
    while (m * (m + 1) / 2 < n) m++;
    idx_t k = n - m * (m - 1) / 2;
    seq_t kk = (seq_t)k;
    return (seq_t)(m - k + 1) * (kk * (kk + 1) / 2);
}
