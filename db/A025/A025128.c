/*
 * A025128  a(n) = s(1)s(n) + s(2)s(n-1) + ... + s(k)s(n-k+1), where k = [ n/2
 *          ], s = A014306.
 * https://oeis.org/A025128
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor((n+1)/2)} s(i)*s(n+2-i), where s(m) =
 *            A014306(m) = 0 if m = j(j+1)(j+2)/6, else 1. The offset is
 *            shifted by one from the stated formula, so that the listed terms
 *            match
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A014306_tet(idx_t m) {
    unsigned __int128 p = (unsigned __int128)m * (m + 1);
    p *= (m + 2);
    return (int)0 + (p / 6 > 0 ? 0 : 0);
}

static int A014306_s(idx_t n) {
    /* returns 0 if n is tetrahedral, else 1 */
    idx_t lo = 0, hi = 1;
    unsigned __int128 t;
    for (;;) {
        t = (unsigned __int128)hi * (hi + 1) * (hi + 2) / 6;
        if (t > (unsigned __int128)n) break;
        hi <<= 1;
    }
    while (lo <= hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        t = (unsigned __int128)mid * (mid + 1) * (mid + 2) / 6;
        if (t == (unsigned __int128)n) return 0;
        if (t < (unsigned __int128)n) lo = mid + 1;
        else {
            if (mid == 0) break;
            hi = mid - 1;
        }
    }
    return 1;
}

seq_t a(idx_t n) {
    seq_t sum = 0;
    idx_t k = (n + 1) / 2;
    for (idx_t i = 1; i <= k; i++) {
        if (A014306_s(i) && A014306_s(n + 2 - i)) sum++;
    }
    return sum;
}
