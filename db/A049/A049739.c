/*
 * A049739  a(n) = Sum_{i=0..n} T(i,n-i), array T as in A049727.
 * https://oeis.org/A049739
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), T(i,j) = (i*j + i + j +
 *            gcd(i,j))/2 + 1
 * Range:     u8 n <= 11, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A049739_gcd(idx_t x, idx_t y)
{
    while (y) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t i = 0; i <= n; i++) {
        idx_t j = n - i;
        seq_t si = (seq_t)i, sj = (seq_t)j;
        seq_t g = (seq_t)A049739_gcd(i, j);
        seq_t num = si * sj + si + sj + g;
        total += num / 2 + 1;
    }
    return total;
}
