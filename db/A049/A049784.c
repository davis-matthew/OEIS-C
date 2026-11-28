/*
 * A049784  a(n) = Sum_{k=1..n} T(n,k), array T as in A049783.
 * https://oeis.org/A049784
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(n,k), T(n,k) = Sum_{j=1..k} (n mod
 *            floor(k/j)) (A049783)
 * Range:     u8 n <= 22, u16 n <= 238, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t k = 1; k <= n; ++k) {
        for (idx_t j = 1; j <= k; ++j) {
            idx_t d = k / j;
            sum += (seq_t)(n % d);
        }
    }
    return sum;
}
