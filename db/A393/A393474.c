/*
 * A393474  Row sums of A393016.
 * https://oeis.org/A393474
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} numerator(8*n^3*k/(k^2+4*n^2))
 * Range:     u8 n <= 2, u16 n <= 7, u32 n <= 72, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    seq_t nn = (seq_t)n;
    seq_t n2 = nn * nn;
    seq_t base = (seq_t)8 * n2 * nn;
    seq_t four_n2 = (seq_t)4 * n2;
    seq_t sum = 0;
    for (idx_t k = 1; k <= n; ++k) {
        seq_t kk = (seq_t)k;
        seq_t num = base * kk;
        seq_t den = kk * kk + four_n2;
        seq_t g = gcd(num, den);
        sum += num / g;
    }
    return sum;
}
