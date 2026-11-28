/*
 * A129690  A129688 * A007318.
 * https://oeis.org/A129690
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = Sum_{j=k..r} B(r,j)*C(j-1,k-1), where B =
 *            A129688 triangle (B(r,r)=1, B(r,j)=2 if r-j>=2 and even, else
 *            0), n-th term read by rows (1-indexed)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    /* find row r: smallest r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t >= n) hi = mid; else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - (idx_t)((unsigned __int128)(r - 1) * r / 2);   /* column, 1-based */

    seq_t c = 1;            /* C(j-1, k-1) at j = k */
    seq_t sum = 0;
    for (idx_t j = k; j <= r; j++) {
        idx_t d = r - j;
        if (d == 0) sum += c;
        else if ((d & 1) == 0) sum += c * 2;
        if (j < r) {
            /* C(j, k-1) = C(j-1, k-1) * j / (j-k+1) */
            c = c * (seq_t)j / (seq_t)(j - k + 1);
        }
    }
    return sum;
}
