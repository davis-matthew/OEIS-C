/*
 * A219865  First differences of A219795.
 * https://oeis.org/A219865
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = A219795(n+1) - A219795(n), where A219795(n) =
 *            Sum_{i=0..floor(n/4)} |2*C(n-3i,i) - 3*C(n-3i-1,i-1)| (i=0 term
 *            is 2), A219795(0)=2
 * Range:     u8 n <= 18, u16 n <= 36, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A219795_term(idx_t r, idx_t i)
{
    if (i == 0) return (seq_t)2;
    seq_t m = (seq_t)r - (seq_t)i;
    seq_t c = 1;
    for (idx_t j = 1; j + 1 <= i; j++) {
        c = c * (m - (seq_t)i + (seq_t)j) / (seq_t)j;
    }
    seq_t big = c * m / (seq_t)i;
    seq_t x = (seq_t)2 * big;
    seq_t y = (seq_t)3 * c;
    if (x >= y) return x - y;
    return y - x;
}

static seq_t A219795_a(idx_t n)
{
    if (n == 0) return (seq_t)2;
    seq_t s = 0;
    for (idx_t i = 0; i <= n / 4; i++) {
        s += A219795_term(n - 2 * i, i);
    }
    return s;
}

seq_t a(idx_t n)
{
    return A219795_a(n + 1) - A219795_a(n);
}
