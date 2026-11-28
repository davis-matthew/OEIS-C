/*
 * A141318  Euler transform of A025225.
 * https://oeis.org/A141318
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   Euler transform of b = A025225, b(k) = 2^k*Catalan(k-1):
 *            Sum_{n>=0} a(n) x^n = Product_{k>=1} 1/(1-x^k)^b(k), with
 *            1/(1-x^k)^b = Sum_{j>=0} C(b+j-1, j) x^(k*j); a(0) = 1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 24, u128 n <= 46,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

/* returns c * m / d exactly, assuming the result is an integer,
   without forming the (possibly overflowing) product c*m */
static seq_t A141318_mul_div(seq_t c, seq_t m, seq_t d)
{
    seq_t g = gcd(c, d);
    c = c / g;
    d = d / g;
    /* now gcd(c, d) = 1, so d divides m */
    return c * (m / d);
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *P = mem_new(seq_t, N + 1);
    seq_t *c = mem_new(seq_t, N + 1);
    P[0] = 1;

    seq_t b = 0;
    for (size_t k = 1; k <= N; k++) {
        /* b(k) = 2^k * Catalan(k-1); b(k) = b(k-1) * 4*(2k-3) / k */
        if (k == 1)
            b = 2;
        else
            b = A141318_mul_div(b, (seq_t)4 * (seq_t)(2 * k - 3), (seq_t)k);

        size_t J = N / k;
        c[0] = 1;
        for (size_t j = 1; j <= J; j++) {
            /* C(b+j-1, j) = C(b+j-2, j-1) * (b+j-1) / j */
            c[j] = A141318_mul_div(c[j - 1], b + (seq_t)(j - 1), (seq_t)j);
        }
        for (size_t i = N; i >= k; i--) {
            seq_t sum = P[i];
            size_t jmax = i / k;
            for (size_t j = 1; j <= jmax; j++)
                sum = sum + c[j] * P[i - k * j];
            P[i] = sum;
            if (i == k)
                break;
        }
    }
    seq_t res = P[N];
    mem_free(P);
    mem_free(c);
    return res;
}
