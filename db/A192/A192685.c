/*
 * A192685  Floor-Sqrt transform of numbers of A051286.
 * https://oeis.org/A192685
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(sqrt(A051286(n))), A051286(n) =
 *            Sum_{k=0..floor(n/2)} binomial(n-k,k)^2
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 25, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A192685_sumsq(idx_t n)
{
    seq_t sum = 1;
    seq_t A = 1;
    idx_t maxk = n / 2;
    for (idx_t k = 1; k <= maxk; ++k)
    {
        seq_t num   = (seq_t)(n - 2*(k-1)) * (seq_t)(n - 2*(k-1) - 1);
        seq_t denom = (seq_t)(n - (k-1)) * (seq_t)k;
        A = (A * num) / denom;
        sum += A * A;
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t s = A192685_sumsq(n);
    if (s < 2) return s;
    seq_t x = s / 2 + 1;
    seq_t y = (x + s / x) / 2;
    while (y < x)
    {
        x = y;
        y = (x + s / x) / 2;
    }
    return x;
}
