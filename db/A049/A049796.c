/*
 * A049796  a(n) = T(n,n-4), array T as in A049790.
 * https://oeis.org/A049796
 *
 * Offset:    5    (a(5) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n-8} floor((n-4)/floor((n-8)/j)) for n >= 9,
 *            and a(n) = n-4 for 5 <= n <= 8
 * Range:     u8 n <= 25, u16 n <= 324, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 996 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 9) {
        if (n < 4) return (seq_t)0;
        return (seq_t)(n - 4);
    }
    idx_t r = n - 4;
    idx_t k = n - 8;
    seq_t res = (seq_t)0;
    seq_t sr = (seq_t)r;
    for (idx_t j = 1; j <= k; ++j) {
        idx_t d = k / j;
        res += sr / (seq_t)d;
    }
    return res;
}
