/*
 * A119933  Row sums of triangle A119932 (denominator triangle for certain
 *          rationals).
 * https://oeis.org/A119933
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{j=1..n} A119932(n,j), where A119932(n,j) =
 *            denominator of Sum_{k=j..n} Sum_{l=j..k} 1/(n*k*l)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 10, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/gcd.h"

static seq_t A119933_den(idx_t i, idx_t j)
{
    seq_t num = 0;
    seq_t den = 1;
    seq_t i_seq = (seq_t)i;

    for (idx_t k = j; k <= i; ++k) {
        seq_t k_seq = (seq_t)k;
        for (idx_t l = j; l <= k; ++l) {
            seq_t l_seq = (seq_t)l;
            seq_t term_den = i_seq * k_seq * l_seq;
            seq_t g = gcd(den, term_den);
            seq_t den_div_g = den / g;
            seq_t l_den = den_div_g * term_den;
            seq_t num_l = term_den / g;
            seq_t new_num = num * num_l + den_div_g;
            seq_t new_den = l_den;
            seq_t g2 = gcd(new_num, new_den);
            if (g2 != 1) {
                new_num = new_num / g2;
                new_den = new_den / g2;
            }
            num = new_num;
            den = new_den;
        }
    }
    return den;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t j = 1; j <= n; ++j)
        sum += A119933_den(n, j);
    return sum;
}
