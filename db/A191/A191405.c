/*
 * A191405  A001951(n)+A001951(n+1).
 * https://oeis.org/A191405
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001951(n) + A001951(n+1), where A001951(n) =
 *            floor(n*sqrt(2)) = isqrt(2*n^2)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A001951_isqrt_seq(seq_t N, seq_t start)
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

static seq_t A001951_a(idx_t n)
{
    if (n < ((idx_t)1 << 63)) {
        unsigned __int128 v = (unsigned __int128)n * (unsigned __int128)n * 2;
        uint64_t r = (uint64_t)isqrt_u128(v);
        return (seq_t)r;
    } else {
        seq_t sn = (seq_t)n;
        return A001951_isqrt_seq(sn * sn * 2, sn * 2);
    }
}

seq_t a(idx_t n)
{
    return A001951_a(n) + A001951_a(n + 1);
}
