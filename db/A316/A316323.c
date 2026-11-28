/*
 * A316323  The square array in A305615 read by antidiagonals.
 * https://oeis.org/A316323
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A269780(n+1) - 1, where A269780 is read by antidiagonals
 *            i+j=k and T(1,j)=(j-1)^2+1; T(i,j)=i^2-2j+2 if i>j;
 *            T(i,j)=j^2-2i+3 otherwise
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n + 1;                 /* 1-based index into A269780 */
    idx_t lo = 2, hi = (idx_t)1 << 33;
    /* smallest k with k*(k-1)/2 >= m */
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 v = ((unsigned __int128)mid * (mid - 1)) / 2;
        if (v >= m) hi = mid; else lo = mid + 1;
    }
    idx_t k = lo;
    idx_t prev = (idx_t)(((unsigned __int128)(k - 1) * (k - 2)) / 2);
    idx_t off = m - prev;            /* 1 .. k-1 */
    idx_t i = off;
    idx_t j = k - off;

    if (i == 1) {
        seq_t t = (seq_t)(j - 1);
        return t * t;
    } else if (i > j) {
        seq_t ti = (seq_t)i;
        return ti * ti + (seq_t)1 - (seq_t)2 * (seq_t)j;
    } else {
        seq_t tj = (seq_t)j;
        return tj * tj + (seq_t)2 - (seq_t)2 * (seq_t)i;
    }
}
