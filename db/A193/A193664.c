/*
 * A193664  Q-residue of A049310 (triangle of coefficients of Fibonacci
 *          polynomials), where Q=Pascal's triangle. (See Comments.)
 * https://oeis.org/A193664
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..floor((n-1)/2)} binomial(n-1-j, j) *
 *            Bell(2*j+1), a(0) = 0. * Derivation: p(n,x) = F(n,x) = Sum_j
 *            C(n-1-j,j) x^(n-1-2j) is the Fibonacci * polynomial. Each
 *            coefficient of x^k is sent to q(n-k-1,x) = (x+1)^(n-k-1) *
 *            (Pascal row), and the Pascal Q-residue of (x+1)^m is Bell(m+1).
 *            S...
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 15, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    idx_t N = 2 * n - 1;                 /* largest Bell index needed */
    seq_t *B   = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t *tmp = mem_new(seq_t, N + 2);

    row[0] = (seq_t)1;
    idx_t len = 1;
    B[0] = (seq_t)1;
    for (idx_t m = 1; m <= N; ++m) {
        tmp[0] = row[len - 1];
        for (idx_t i = 1; i <= len; ++i)
            tmp[i] = tmp[i - 1] + row[i - 1];
        ++len;
        seq_t *sw = row; row = tmp; tmp = sw;
        B[m] = row[0];
    }

    seq_t s = (seq_t)0;
    for (idx_t j = 0; 2 * j <= n - 1; ++j)
        s += binomial(n - 1 - j, j) * B[2 * j + 1];

    mem_free(B);
    mem_free(row);
    mem_free(tmp);
    return s;
}
