/*
 * A287803  Positions of 1 in A287801; complement of A287802.
 * https://oeis.org/A287803
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 3*(n-1) + 1 if n is in A000201 (lower Wythoff), else
 *            3*(n-1) + 3 (n in A001950); one 1 per block of A287801
 * Range:     u8 n <= 85, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static unsigned __int128 A287803_lowerw(unsigned __int128 m)
{
    unsigned __int128 r = isqrt_u128(5 * m * m);
    return (m + r) / 2;
}

seq_t a(idx_t n)
{
    unsigned __int128 N = (unsigned __int128)n;
    unsigned __int128 L = A287803_lowerw(N);
    unsigned __int128 m = L - N + 1;
    int lower = (A287803_lowerw(m) == N);
    seq_t base = (seq_t)3 * ((seq_t)n - 1);
    return base + (lower ? 1 : 3);
}
