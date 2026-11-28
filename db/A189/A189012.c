/*
 * A189012  Positions of 0 in A189011; complement of A189013.
 * https://oeis.org/A189012
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189011, found by scanning m =
 *            1, 2, ... A189011: b(1)=0; b(T(k))=b(k) for triangular
 *            T(k)=k(k+1)/2; otherwise b(m)=1-b(m-floor((sqrt(8m+1)-1)/2))
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A189012_isqrt(idx_t x)
{
    idx_t lo = 0, hi = 4294967296ULL, ans = 0;
    while (lo <= hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (mid == 0 || mid <= x / mid) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    return ans;
}

static int A189012_b(idx_t m)
{
    int flip = 0;
    while (m > 1) {
        idx_t t = 8 * m + 1;
        idx_t s = A189012_isqrt(t);
        idx_t k = (s - 1) / 2;
        if (s * s == t) {
            m = k;
        } else {
            m -= k;
            flip ^= 1;
        }
    }
    return flip;
}

seq_t a(idx_t n)
{
    idx_t m = 0, cnt = 0;
    while (cnt < n) {
        m++;
        if (A189012_b(m) == 0) cnt++;
    }
    return (seq_t)m;
}
