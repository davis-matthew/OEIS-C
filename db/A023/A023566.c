/*
 * A023566  Convolution of A023531 and A014306.
 * https://oeis.org/A023566
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k>=1, s=k(k+3)/2 <= n+1} A014306(n+1-s), where
 *            A014306(m) = 0 if m is tetrahedral m(m+1)(m+2)/6, else 1
 *            (convolution of A023531 and A014306, offset shifted to match
 *            OEIS)
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A014306_tetra(idx_t m) {
    unsigned __int128 p = (unsigned __int128)m * (m + 1);
    p *= (m + 2);
    p /= 6;
    return (seq_t)p;
}

static seq_t A014306_a(idx_t n) {
    idx_t low = 0, high = 1;
    while (A014306_tetra(high) <= (seq_t)n) {
        high <<= 1;
    }
    while (low <= high) {
        idx_t mid = low + ((high - low) >> 1);
        seq_t v = A014306_tetra(mid);
        if (v == (seq_t)n)
            return 0;
        else if (v < (seq_t)n)
            low = mid + 1;
        else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return 1;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    idx_t lim = n + 1;
    for (idx_t k = 1; ; k++) {
        unsigned __int128 s = (unsigned __int128)k * (k + 3) / 2;
        if (s > (unsigned __int128)lim) break;
        total += A014306_a(lim - (idx_t)s);
    }
    return total;
}
