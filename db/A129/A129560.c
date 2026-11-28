/*
 * A129560  A054523 * A128174.
 * https://oeis.org/A129560
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Sum_{j=k..r, j == r (mod 2), k | j} phi(j/k), triangle
 *            read by rows (the A128174 * A054523 product order, which matches
 *            the listed terms); a(n) = T(r,k) where r(r+1)/2 >= n > (r-1)r/2
 *            and k = n - (r-1)r/2
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient.h"

seq_t a(idx_t n)
{
    /* minimal row r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 s = (unsigned __int128)mid * (mid + 1) / 2;
        if (s >= n) hi = mid; else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - (idx_t)((unsigned __int128)(r - 1) * r / 2);

    seq_t sum = 0;
    idx_t mmax = r / k;
    for (idx_t m = 1; m <= mmax; ++m) {
        idx_t j = k * m;
        if (((r - j) & 1) == 0)
            sum += totient(m);
    }
    return sum;
}
