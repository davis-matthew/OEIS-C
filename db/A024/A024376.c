/*
 * A024376  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [
 *          (n+1)/2 ], s = A023532, t = A014306.
 * https://oeis.org/A024376
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n+1-i), k = floor((n+1)/2), s =
 *            A023532 (s(m)=0 iff 8m+9 is a square, else 1), t = A014306
 *            (t(m)=0 iff m is tetrahedral m'(m'+1)(m'+2)/6, else 1)
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A024376_isqrt(unsigned __int128 x)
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

static int A023532_a(idx_t n)
{
    unsigned __int128 val = (unsigned __int128)8 * (unsigned __int128)n + 9;
    uint64_t sq = A024376_isqrt(val);
    return ((unsigned __int128)sq * sq == val) ? 0 : 1;
}

static unsigned __int128 A014306_tet(uint64_t m)
{
    unsigned __int128 p = (unsigned __int128)m * (m + 1);
    p *= (m + 2);
    return p / 6;
}

static int A014306_a(idx_t n)
{
    uint64_t low = 0, high = 1;
    while (A014306_tet(high) <= (unsigned __int128)n) high <<= 1;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        unsigned __int128 v = A014306_tet(mid);
        if (v == (unsigned __int128)n) return 0;
        else if (v < (unsigned __int128)n) low = mid + 1;
        else { if (mid == 0) break; high = mid - 1; }
    }
    return 1;
}

seq_t a(idx_t n)
{
    idx_t k = (n + 1) / 2;
    seq_t sum = 0;
    for (idx_t i = 1; i <= k; i++) {
        if (A023532_a(i) && A014306_a(n + 1 - i))
            sum++;
    }
    return sum;
}
