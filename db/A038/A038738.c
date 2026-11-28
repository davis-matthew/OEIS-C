/*
 * A038738  Path-counting array T(i,j) obtained from array t in A038792 by
 *          T(i,j)=t(2i+1,j).
 * https://oeis.org/A038738
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{s=0..k-1} C(2n-1-s, s), 1<=k<=n, read by rows;
 *            a(n) = T(r,k) where r(r-1)/2 < n <= r(r+1)/2 and k = n -
 *            r(r-1)/2
 * Range:     u8 n <= 24, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t T038738_binom(idx_t n, idx_t k)
{
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; ++i) {
        res = res * (seq_t)(n - k + i);
        res = res / (seq_t)i;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t start = 0; /* number of terms before row r */
    while (start + r < n) {
        start += r;
        ++r;
    }
    idx_t k = n - start;          /* 1..r */
    idx_t m = 2 * r - 1;
    seq_t sum = 0;
    for (idx_t s = 0; s < k; ++s) {
        sum = sum + T038738_binom(m - s, s);
    }
    return sum;
}
