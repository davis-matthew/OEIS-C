/*
 * A024366  a(n) = s(1)s(n) + s(2)s(n-1) + ... + s(k)s(n+1-k), where k = [
 *          (n+1)/2 ], s = A023532.
 * https://oeis.org/A024366
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*s(n+1-i), k = floor((n+1)/2), s =
 *            A023532 (s(m)=0 iff 8m+9 is a perfect square, else 1)
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A023532_s(idx_t m)
{
    unsigned __int128 v = (unsigned __int128)8 * m + 9;
    uint64_t lo = 0, hi = (uint64_t)1 << 34;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * mid <= v) lo = mid;
        else hi = mid - 1;
    }
    return ((unsigned __int128)lo * lo == v) ? 0 : 1;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    idx_t k = (n + 1) / 2;
    for (idx_t i = 1; i <= k; i++) {
        if (A023532_s(i) && A023532_s(n + 1 - i)) sum++;
    }
    return sum;
}
