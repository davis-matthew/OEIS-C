/*
 * A127737  A002260 * A127701.
 * https://oeis.org/A127737
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = k^2 + (k+1) for 1 <= k < r, T(r,r) = r^2; a(n) is read
 *            row by row (A002260 * A127701 as lower triangular matrices)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

seq_t a(idx_t n) {
    uint64_t m = (isqrt_u64(8 * (uint64_t)n - 7) - 1) / 2;
    while (m > 0 && m * (m + 1) / 2 >= n) m--;
    while ((m + 1) * (m + 2) / 2 < n) m++;
    uint64_t r = m + 1;
    uint64_t k = n - m * (m + 1) / 2;
    seq_t kk = (seq_t)k;
    seq_t v = kk * kk;
    if (k < r) v += kk + 1;
    return v;
}
