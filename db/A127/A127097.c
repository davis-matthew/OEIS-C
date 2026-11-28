/*
 * A127097  Triangle T(n,m) = A127093 * A126988 read by rows.
 * https://oeis.org/A127097
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,m) = m*sigma_2(n/m) if m divides n, else 0; read by rows,
 *            a(n) = T(r,c) with r(r-1)/2 < n <= r(r+1)/2
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A127097_sigma2(idx_t m)
{
    seq_t s = 0;
    for (idx_t d = 1; d * d <= m; d++) {
        if (m % d == 0) {
            idx_t e = m / d;
            s += (seq_t)d * (seq_t)d;
            if (e != d) s += (seq_t)e * (seq_t)e;
        }
    }
    return s;
}

seq_t a(idx_t n)
{
    idx_t low = 1, high = n;
    while (low < high) {
        idx_t mid = low + (high - low) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= n) high = mid;
        else low = mid + 1;
    }
    idx_t r = low;
    idx_t prev = (idx_t)((unsigned __int128)(r - 1) * r / 2);
    idx_t c = n - prev;
    if (r % c != 0) return (seq_t)0;
    return (seq_t)c * A127097_sigma2(r / c);
}
