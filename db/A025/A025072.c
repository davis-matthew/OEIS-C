/*
 * A025072  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2 ], s =
 *          A023532, t = (odd natural numbers).
 * https://oeis.org/A025072
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n-i+1), k = floor((n+1)/2), t(j) =
 *            2j+1, s = A023532 (s(i)=0 iff 8i+9 is a square, else 1)
 * Range:     u8 n <= 20, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline uint64_t A025072_isqrt(unsigned __int128 x)
{
    uint64_t lo = 0, hi = (uint64_t)1 << 34, mid, r = 0;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq == x) return mid;
        if (sq < x) { lo = mid + 1; r = mid; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    return r;
}

static int A025072_s(uint64_t i)
{
    unsigned __int128 val = (unsigned __int128)8 * i + 9;
    uint64_t r = A025072_isqrt(val);
    return ((unsigned __int128)r * r == val) ? 0 : 1;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    idx_t k = (n + 1) / 2;
    for (idx_t i = 1; i <= k; i++) {
        if (A025072_s(i))
            sum += (seq_t)2 * (seq_t)(n - i + 1) + 1;
    }
    return sum;
}
