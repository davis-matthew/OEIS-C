/*
 * A025066  a(n) = s(1)s(n) + s(2)s(n-1) + ... + s(k)s(n-k+1), where k = [ n/2
 *          ] and s = A023532.
 * https://oeis.org/A025066
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor((n+1)/2)} s(i)*s(n+2-i), s = A023532
 *            (offset 0, s(x)=0 iff 8x+9 is a square, else 1); this is the
 *            entry's convolution with the index shifted to match the listed
 *            terms
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A023532_s(uint64_t x)
{
    unsigned __int128 v = (unsigned __int128)8 * x + 9;
    uint64_t lo = 0, hi = (uint64_t)1 << 34, r = 0;
    while (lo <= hi) {
        uint64_t mid = (lo + hi) >> 1;
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq == v) return 0;
        if (sq < v) { r = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    (void)r;
    return 1;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    uint64_t k = ((uint64_t)n + 1) / 2;
    for (uint64_t i = 1; i <= k; i++) {
        if (A023532_s(i) && A023532_s((uint64_t)n + 2 - i)) sum++;
    }
    return sum;
}
