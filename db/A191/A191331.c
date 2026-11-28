/*
 * A191331  Positions of 2 in A191329.
 * https://oeis.org/A191331
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A005652(n), where A005652(n) is the n-th k >= 1 with k
 *            + floor(sqrt(5*k^2)) odd; computed by a linear search
 * Range:     u8 n <= 63, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

seq_t a(idx_t n)
{
    uint64_t k = 0;
    idx_t count = 0;
    while (count < n) {
        k++;
        if (((k + isqrt_u64(5 * k * k)) & 1) == 1)
            count++;
    }
    return (seq_t)2 * (seq_t)k;
}
