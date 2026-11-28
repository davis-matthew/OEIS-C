/*
 * A163765  Inverse binomial transform of A048775 (assuming offset zero in
 *          both sequences).
 * https://oeis.org/A163765
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} (-1)^(n-1-k) * C(n-1,k) * b(k), where b(k)
 *            = A048775 shifted = C(2k+3,k+2) - (k+2) = 1, 7, 31, 121,
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    seq_t pos = 0, neg = 0;
    seq_t p = 1;   /* C(m,k) */
    seq_t c = 3;   /* C(2k+3,k+2) */
    for (idx_t k = 0; k <= m; k++) {
        seq_t b = c - (seq_t)(k + 2);
        seq_t term = p * b;
        if (((m - k) & 1) == 0) pos += term; else neg += term;

        /* advance p to C(m,k+1) */
        if (k < m) {
            seq_t num = (seq_t)(m - k);
            seq_t den = (seq_t)(k + 1);
            seq_t g = gcd(p, den);
            p = p / g; den = den / g;
            g = gcd(num, den);
            num = num / g; den = den / g;
            p = p * num;
        }
        /* advance c to C(2k+5,k+3) = c * 2*(2k+5)/(k+3) */
        {
            seq_t num = (seq_t)2 * (seq_t)(2 * k + 5);
            seq_t den = (seq_t)(k + 3);
            seq_t g = gcd(c, den);
            c = c / g; den = den / g;
            g = gcd(num, den);
            num = num / g; den = den / g;
            c = c * num;
        }
    }
    return pos - neg;
}
