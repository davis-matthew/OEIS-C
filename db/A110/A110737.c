/*
 * A110737  Row sums in A112668.
 * https://oeis.org/A110737
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (b^n - 1)/(b - 1) = Sum_{i=0}^{n-1} b^i, where b is the
 *            smallest integer >= 2 with n | Sum_{i=0}^{n-1} b^i (found by
 *            search; b <= n+1)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 388 terms through n = 388 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t b;
    for (b = 2; ; ++b) {
        idx_t cur = 1 % n, sum = 1 % n;
        idx_t k;
        for (k = 1; k < n; ++k) {
            cur = (cur * (b % n)) % n;
            sum = (sum + cur) % n;
        }
        if (sum == 0) break;
    }
    seq_t total = 0, p = 1;
    idx_t i;
    for (i = 0; i < n; ++i) {
        total += p;
        p *= (seq_t)b;
    }
    return total;
}
