/*
 * A128187  Matrix product A128174 * A051731 read by rows.
 * https://oeis.org/A128187
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(n,k) = #{j in [k,n] : j == n (mod 2), k | j}; a(n) = T(r,k)
 *            read by rows
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 s = (unsigned __int128)mid * (mid + 1) / 2;
        if (s >= n) hi = mid; else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t prev = (idx_t)((unsigned __int128)(r - 1) * r / 2);
    idx_t k = n - prev;
    idx_t q = r / k;
    idx_t cnt;
    if (k % 2 == 0) {
        cnt = (r % 2 == 0) ? q : 0;
    } else {
        cnt = (r % 2 == 0) ? q / 2 : (q + 1) / 2;
    }
    return (seq_t)cnt;
}
