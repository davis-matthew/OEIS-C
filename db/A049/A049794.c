/*
 * A049794  a(n) = T(n,n-2), array T as in A049790.
 * https://oeis.org/A049794
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n-2,n-4) = Sum_{j=1..n-4} floor((n-2)/floor((n-4)/j))
 *            for n >= 5, with a(3) = 1, a(4) = 2
 * Range:     u8 n <= 22, u16 n <= 321, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 3) return (seq_t)1;
    if (n == 4) return (seq_t)2;
    if (n < 3) return (seq_t)0;

    idx_t k = n - 4;
    seq_t r = (seq_t)(n - 2);
    seq_t res = (seq_t)0;
    for (idx_t j = 1; j <= k; ++j) {
        idx_t d = k / j;
        res += r / (seq_t)d;
    }
    return res;
}
