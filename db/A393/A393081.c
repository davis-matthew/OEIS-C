/*
 * A393081  Third column of A392806.
 * https://oeis.org/A393081
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum over base-5 digit blocks: with m = 5^e*q, 5 not
 *            dividing q, k = q mod 5, n' = floor(q/5), a(m) = a(5^(e+1)*n') +
 *            k*max(0, 2*5^e*Sum_{i=1..n'} A055457(i) - A392137(e)), a(0) = 0;
 *            A392137(e) = 5*A392137(e-1) + 2*5^e - 1
 * Range:     u8 n <= 98, u16 n <= 9373, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t total = 0;
    idx_t m = n;
    while (m > 0) {
        /* e = 5-adic valuation of m, p5 = 5^e */
        int e = 0;
        idx_t p5 = 1;
        while ((m / p5) % 5 == 0) {
            p5 *= 5;
            e++;
        }
        idx_t q = m / p5;
        idx_t k = q % 5;
        idx_t np = q / 5;

        /* S = sum_{i=1..np} A055457(i) = np + v5(np!) */
        idx_t S = np;
        {
            idx_t t = np;
            while (t > 0) {
                t /= 5;
                S += t;
            }
        }

        /* A392137(e) */
        seq_t A = 0;
        seq_t pw = 1;
        for (int i = 1; i <= e; ++i) {
            pw = pw * (seq_t)5;
            A = (seq_t)5 * A + (seq_t)2 * pw - (seq_t)1;
        }

        seq_t X = (seq_t)2 * (seq_t)p5 * (seq_t)S;
        if (X > A) {
            total += (seq_t)k * (X - A);
        }

        m = np * p5 * 5;
    }
    return total;
}
