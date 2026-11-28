/*
 * A194248  Partial sums of A194247.
 * https://oeis.org/A194248
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A194247(j), where A194247(j) = j - 1 -
 *            floor(L_j*sqrt(5)) + Sum_{k=1..j} floor(k*sqrt(5)) and L_j =
 *            j*(j+1)/2. All square roots are exact integer square roots
 * Range:     u8 n <= 3, u16 n <= 14, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A194248_isqrt(seq_t x)
{
    seq_t res = 0;
    seq_t bit = 1;
    while (bit <= (x >> 2)) bit <<= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t T = 0;      /* sum floor(k*sqrt5) */
    seq_t L = 0;      /* triangular number */
    seq_t total = 0;
    for (idx_t j = 1; j <= n; ++j) {
        seq_t sj = (seq_t)j;
        T += A194248_isqrt((seq_t)5 * sj * sj);
        L += sj;
        seq_t fl = A194248_isqrt((seq_t)5 * L * L);
        seq_t term = (sj - 1) + T - fl;
        total += term;
    }
    return total;
}
