/*
 * A286909  Positions of 1 in A286907; complement of A286908.
 * https://oeis.org/A286909
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2*A001951(n) = 2*floor(n*sqrt(2)) = 2*isqrt(2*n^2), n >=
 *            1
 * Range:     u8 n <= 90, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A286909_isqrt_seq(seq_t N, seq_t start)
{
    seq_t x = start;
    if (x == 0)
        return x;
    for (;;) {
        seq_t y = (x + N / x) / 2;
        if (y >= x)
            break;
        x = y;
    }
    while (x * x > N)
        x--;
    while ((x + 1) * (x + 1) <= N)
        x++;
    return x;
}

static seq_t A286909_floor(idx_t n)
{
    if (n < ((idx_t)1 << 63)) {
        unsigned __int128 v = (unsigned __int128)n * (unsigned __int128)n * 2;
        uint64_t r = (uint64_t)isqrt_u128(v);
        return (seq_t)r;
    } else {
        seq_t sn = (seq_t)n;
        return A286909_isqrt_seq(sn * sn * 2, sn * 2);
    }
}

seq_t a(idx_t n)
{
    return (seq_t)2 * A286909_floor(n);
}
