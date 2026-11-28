/*
 * A049793  a(n) = T(n,n-1), array T as in A049790.
 * https://oeis.org/A049793
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n-2} floor((n-1)/floor((n-2)/j)) for n >= 3,
 *            a(2) = 1; i.e. a(n) = T(n-1,n-2) with T(r,k) = Sum_{j=1..k}
 *            floor(r/floor(k/j)) as in A049790
 * Range:     u8 n <= 21, u16 n <= 320, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 2) return (seq_t)1;
    idx_t m = n - 1;
    idx_t k = n - 2;
    seq_t res = (seq_t)0;
    for (idx_t j = 1; j <= k; ++j) {
        idx_t d = k / j;
        res += (seq_t)(m / d);
    }
    return res;
}
