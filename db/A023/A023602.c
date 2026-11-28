/*
 * A023602  Convolution of A023532 and A000201.
 * https://oeis.org/A023602
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A023532(k)*A000201(n+1-k), where A023532(k)
 *            = 0 if 8k+9 is a perfect square, else 1, and A000201(m) =
 *            floor(m*phi)
 * Range:     u8 n <= 20, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static unsigned __int128 A023532_a(uint64_t k)
{
    unsigned __int128 v = (unsigned __int128)8 * k + 9;
    unsigned __int128 r = isqrt_u128(v);
    return (r * r == v) ? 0 : 1;
}

static unsigned __int128 A000201_a(uint64_t m)
{
    unsigned __int128 N = (unsigned __int128)m;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    return N + (r - N) / 2;
}

seq_t a(idx_t n)
{
    unsigned __int128 s = 0;
    uint64_t k;
    for (k = 1; k <= (uint64_t)n; k++) {
        if (A023532_a(k))
            s += A000201_a((uint64_t)n + 1 - k);
    }
    return (seq_t)(uint64_t)s;
}
