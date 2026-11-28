/*
 * A247653  Write 2n as a product of numbers of the form 4k+2 (A016825) so as
 *          to minimize the sum of the factors; a(n) is this sum.
 * https://oeis.org/A247653
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2 min (o_1 + ... + o_r) over o_1 ... o_r = the odd part of n
 *            (o_i odd, ones allowed), r = v2(n) + 1
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* 2n = prod of r numbers 2*o_i (o_i odd), r = v2(n) + 1 since each factor
   = 2 (mod 4) carries one factor 2; so the o_i multiply to the odd part m of
   n, and a(n) = 2 min sum o_i over factorisations of m into at most r
   factors (the rest 1). The minimum is searched over nondecreasing divisor
   chains. (The old search missed splits such as 675 = 25*27: a(1350) =
   2*(25+27) = 104.) */
static uint64_t A247653_best(uint64_t m, unsigned r, uint64_t lo)
{
    uint64_t best, d;
    if (m == 1) return r;                    /* r factors equal to 1 */
    if (r == 1) return m;
    best = m + (r - 1);                      /* m itself and r-1 ones */
    for (d = lo; d * d <= m; d += 2) {       /* smallest factor d >= lo */
        if (m % d == 0) {
            uint64_t s = d + A247653_best(m / d, r - 1, d);
            if (s < best) best = s;
        }
    }
    return best;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    unsigned r = 1;
    if (m == 0) return (seq_t)0;
    while (m % 2 == 0) { m /= 2; r++; }
    return (seq_t)(2 * A247653_best(m, r, 3));
}
