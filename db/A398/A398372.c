/*
 * A398372  Triangle of denominators of coefficients of the polynomials
 *          generating the rows in A398004.
 * https://oeis.org/A398372
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabf, easy, frac, nonn
 * Formula:   a(n) = denominator of the coefficient of x^(k-i) in the row
 *            polynomial A(x,k), where A(x,1) = x, A(x,k) = A(x,k-1) +
 *            sum_{m=1..x} ... via A(x,k) - A(x-1,k) = A(x,k-1) + x + k,
 *            A(1,k) = k; rows have k+1 entries, row k starts at n = k(k+1)/2
 * Range:     u8 n <= 12, u16 n <= 31, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

static seq_t A398372_a(idx_t n)
{
    idx_t k = 1;
    while (((seq_t)(k + 1) * (seq_t)(k + 2)) / 2 <= (seq_t)n) k++;
    idx_t pos = n - (idx_t)(((seq_t)k * (seq_t)(k + 1)) / 2);   /* 0..k */
    size_t K = (size_t)k;
    size_t deg = K - (size_t)pos;       /* power of n */
    if (deg == 0) return (seq_t)1;      /* constant term is an integer (0 or -k) */

    /* Binomial-basis coefficients b[j], j>=1 (nonnegative); b0 kept separately */
    seq_t *b = mem_new(seq_t, K + 3);
    seq_t *nb = mem_new(seq_t, K + 3);
    long long b0 = 0;
    b[1] = 1;
    for (size_t kk = 2; kk <= K; kk++) {
        long long q0 = b0 + (long long)kk;
        b[1] += 1;                       /* add the "+n" term */
        for (size_t j = 0; j <= kk + 1; j++) nb[j] = 0;
        nb[1] = (seq_t)q0;
        for (size_t j = 1; j < kk; j++) {
            nb[j + 1] += b[j];
            nb[j] += b[j];
        }
        for (size_t j = 0; j <= kk; j++) b[j] = nb[j];
        b0 = -(long long)kk;
    }

    /* factorials */
    seq_t *f = mem_new(seq_t, K + 2);
    f[0] = 1;
    for (size_t j = 1; j <= K; j++) f[j] = f[j - 1] * (seq_t)j;

    /* unsigned Stirling numbers of the first kind c(j, deg), j = 0..K */
    seq_t *c = mem_new(seq_t, K + 2);
    seq_t *c2 = mem_new(seq_t, K + 2);
    for (size_t i = 0; i <= K + 1; i++) c[i] = 0;
    c[0] = 1;                            /* row j = 0 */
    seq_t pos_sum = 0, neg_sum = 0;
    for (size_t j = 1; j <= K; j++) {
        for (size_t i = 0; i <= K + 1; i++) c2[i] = 0;
        for (size_t i = 0; i <= j; i++) {
            seq_t v = (seq_t)(j - 1) * c[i];
            if (i > 0) v += c[i - 1];
            c2[i] = v;
        }
        for (size_t i = 0; i <= K + 1; i++) c[i] = c2[i];
        if (j >= deg) {
            seq_t term = b[j] * c[deg] * (f[K] / f[j]);
            if (((j - deg) & 1) == 0) pos_sum += term;
            else neg_sum += term;
        }
    }
    seq_t num = pos_sum >= neg_sum ? pos_sum - neg_sum : neg_sum - pos_sum;
    seq_t g = gcd(num, f[K]);
    seq_t den = f[K] / g;

    mem_free(b); mem_free(nb); mem_free(f); mem_free(c); mem_free(c2);
    return den;
}

seq_t a(idx_t n)
{
    return A398372_a(n);
}
