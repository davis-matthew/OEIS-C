/*
 * A045837  a(n) = A005888(n)/2.
 * https://oeis.org/A045837
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005888(n)/2, where A005888(n) = #{(a,b,m):
 *            2(2a+1)^2+3(2b+1)^2+4(3m+1)^2 = n} + #{(a,b,m):
 *            2(2a+1)^2+12b^2+(6m+1)^2 = n} (direct count)
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 79 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

static uint64_t A005888_count(uint64_t N)
{
    uint64_t cnt = 0;
    uint64_t u, v, b;

    for (u = 1; 2 * u * u <= N; u += 2) {
        for (v = 1; 2 * u * u + 3 * v * v <= N; v += 2) {
            uint64_t r = N - 2 * u * u - 3 * v * v;
            if (r % 4 != 0) continue;
            r /= 4;
            uint64_t s = isqrt_u64(r);
            if (s * s != r) continue;
            if (s % 3 != 0) cnt += 4;
        }
    }

    for (u = 1; 2 * u * u <= N; u += 2) {
        for (b = 0; 2 * u * u + 12 * b * b <= N; b++) {
            uint64_t r = N - 2 * u * u - 12 * b * b;
            uint64_t s = isqrt_u64(r);
            if (s * s != r) continue;
            if (s % 6 == 1 || s % 6 == 5)
                cnt += (b == 0) ? 2 : 4;
        }
    }

    return cnt;
}

seq_t a(idx_t n)
{
    return (seq_t)(A005888_count((uint64_t)n) / 2);
}
