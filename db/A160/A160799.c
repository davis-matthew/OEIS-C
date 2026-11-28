/*
 * A160799  Partial sums of A160410.
 * https://oeis.org/A160799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=0..n-1} A160410(m), with A160410(m) =
 *            4*Sum_{k=0..m-1} 3^popcount(k)
 * Range:     u8 n <= 6, u16 n <= 39, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static unsigned A160799_pc(idx_t x)
{
    unsigned c = 0;
    while (x) { x &= x - 1; ++c; }
    return c;
}

seq_t a(idx_t n)
{
    seq_t p3[65];
    p3[0] = (seq_t)1;
    for (unsigned i = 1; i < 65; ++i) p3[i] = p3[i-1] * (seq_t)3;

    seq_t S = 0, total = 0;
    for (idx_t m = 0; m < n; ++m) {
        total += S;
        S += p3[A160799_pc(m)];
    }
    return total * (seq_t)4;
}
