/*
 * A167271  Triangle read by rows: T(n,k) = A167269(n/k-1, k-1) if k divides
 *          n, T(n,k) = 0 otherwise.
 * https://oeis.org/A167271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A167269(n/k-1, k-1) if k | n, else 0; with j=k-1,
 *            r=j+n/k-1: T = 1 if j even, else binomial(r-(j-1)/2, (j+1)/2)
 * Range:     u8 n <= 1275, u16 n <= 1275, u32 n <= 1275, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n) {
    /* find row R with R(R-1)/2 < n <= R(R+1)/2 */
    idx_t lo = 1, hi = 6000000000ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        unsigned __int128 t = ((unsigned __int128)mid * (mid + 1)) / 2;
        if (t >= n) hi = mid; else lo = mid + 1;
    }
    idx_t R = lo;
    idx_t k = n - (idx_t)(((unsigned __int128)R * (R - 1)) / 2);
    idx_t row = R;
    if (row % k != 0) return (seq_t)0;
    idx_t j = k - 1;
    if ((j & 1U) == 0) return (seq_t)1;
    idx_t r = j + row / k - 1;
    idx_t m = (j - 1) / 2;
    return binomial(r - m, m + 1);
}
