/*
 * A049818  a(n) = Sum_{k=1..n, m=1..n} T(m,k), array T as in A049816.
 * https://oeis.org/A049818
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} Sum_{k=1..m} T(m,k), where T(m,k) = number
 *            of nonzero remainders in the Euclidean algorithm on (m,k)
 *            (A049816). Direct summation
 * Range:     u8 n <= 20, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static inline idx_t A049818_count(idx_t x, idx_t y)
{
    idx_t cnt = 0;
    while (y != 0) {
        idx_t r = x % y;
        if (r != 0) cnt++;
        x = y;
        y = r;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t m = 1; m <= n; m++) {
        idx_t row = 0;
        for (idx_t k = 1; k <= m; k++) {
            row += A049818_count(m, k);
        }
        total += (seq_t)row;
    }
    return total;
}
