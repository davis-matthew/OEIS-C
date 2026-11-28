/*
 * A024373  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [
 *          (n+1)/2 ], s = A023532, t = A000201 (lower Wythoff sequence).
 * https://oeis.org/A024373
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n+1-i), k = floor((n+1)/2), s(i) = 0
 *            if 8*i+9 is a perfect square else 1 (A023532), t(m) =
 *            floor(m*phi) (A000201)
 * Range:     u8 n <= 23, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A000201_t(uint64_t m)
{
    unsigned __int128 N = (unsigned __int128)m;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    return (uint64_t)(N + (r - N) / 2);
}

static int A023532_s(uint64_t i)
{
    unsigned __int128 v = (unsigned __int128)8 * i + 9;
    unsigned __int128 r = isqrt_u128(v);
    return (r * r == v) ? 0 : 1;
}

seq_t a(idx_t n)
{
    uint64_t k = ((uint64_t)n + 1) / 2;
    seq_t sum = 0;
    for (uint64_t i = 1; i <= k; i++) {
        if (A023532_s(i))
            sum += (seq_t)A000201_t((uint64_t)n + 1 - i);
    }
    return sum;
}
