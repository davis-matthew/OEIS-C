/*
 * A356386  a(n) is the number of occurrences of n in A356384.
 * https://oeis.org/A356386
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of m >= 0 with A356384(m) = n; computed by
 *            searching backwards from x_{n-1} in 1..n-1 through preimages of
 *            x -> x - digitsum_b(x)
 * Range:     u8 n <= 21, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A356386_ds(seq_t x, seq_t b)
{
    seq_t s = 0;
    while (x > 0) {
        s += x % b;
        x /= b;
    }
    return s;
}

/* count chains with x_k = t, where x_1 = m */
static seq_t A356386_f(seq_t t, idx_t k)
{
    if (k == 1) return (seq_t)1;
    seq_t b = (seq_t)k;
    int d = 0;
    seq_t u = t;
    while (u > 0) { d++; u /= b; }
    seq_t lim = t + (b - 1) * (seq_t)(d + 3);
    seq_t total = 0;
    for (seq_t y = t + 1; y <= lim; ++y) {
        if (y - A356386_ds(y, b) == t)
            total += A356386_f(y, k - 1);
    }
    return total;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    seq_t total = 0;
    for (idx_t t = 1; t < n; ++t)
        total += A356386_f((seq_t)t, n - 1);
    return total;
}
