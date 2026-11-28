/*
 * A076662  First differences of A007066.
 * https://oeis.org/A076662
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007066(n+1) - A007066(n), with A007066(1) = 1 and
 *            A007066(n) = floor((n-1)*phi^2) + 2 for n >= 2
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static unsigned __int128 A007066_f(uint64_t m)
{
    unsigned __int128 M, N, r;
    if (m == 0) return 1;
    M = (unsigned __int128)m;
    N = M * M * 5;
    r = isqrt_u128(N);
    return (M + r) / 2 + M + 2;
}

seq_t a(idx_t n)
{
    unsigned __int128 d = A007066_f((uint64_t)n) - A007066_f((uint64_t)(n - 1));
    return (seq_t)(uint64_t)d;
}
