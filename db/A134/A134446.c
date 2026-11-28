/*
 * A134446  A128174 * A002260.
 * https://oeis.org/A134446
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = k*(floor((n-k)/2)+1), 1<=k<=n, read by rows (A128174 *
 *            A002260 as lower triangular matrices)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    /* find minimal row r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = n;
    if (hi > 6500000000ULL) hi = 6500000000ULL;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 s = (unsigned __int128)mid * (mid + 1) / 2;
        if (s >= n) hi = mid; else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t prev = (idx_t)((unsigned __int128)(r - 1) * r / 2);
    idx_t c = n - prev;
    idx_t cnt = (r - c) / 2 + 1;
    return (seq_t)c * (seq_t)cnt;
}
