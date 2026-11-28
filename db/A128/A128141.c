/*
 * A128141  A122432 (unsigned) * A128132.
 * https://oeis.org/A128141
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(i,j) = j*C(i-j+2,2) - C(i-j+1,2), 1<=j<=i (unsigned A122432 *
 *            A128132); a(n) = T(i,j) read by rows, n = i(i-1)/2 + j
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* smallest i with i(i+1)/2 >= n, by binary search */
    unsigned long long lo = 1, hi = 1;
    while ((unsigned __int128)hi * (hi + 1) / 2 < (unsigned __int128)n)
        hi <<= 1;
    while (lo < hi) {
        unsigned long long mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 >= (unsigned __int128)n)
            hi = mid;
        else
            lo = mid + 1;
    }
    unsigned long long i = lo;
    unsigned long long j = (unsigned long long)((unsigned __int128)n - (unsigned __int128)i * (i - 1) / 2);
    unsigned long long d = i - j;

    seq_t dd = (seq_t)d;
    seq_t t1 = (dd + 2) * (dd + 1) / 2;
    seq_t t2 = (dd + 1) * dd / 2;
    return (seq_t)j * t1 - t2;
}
