/*
 * A121277  Row sums of triangle A062993.
 * https://oeis.org/A121277
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), T(n,k) = binomial((k+2)*(n-k),
 *            n-k)/((k+1)*(n-k)+1) * = [Prod_{j=(k+1)*m+2..(k+2)*m} j] / m!, m
 *            = n-k (Fuss-Catalan numbers)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 22, u128 n <= 37,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static void A121277_addfac(idx_t x, int *e, int sgn)
{
    idx_t d;
    for (d = 2; d * d <= x; ++d) {
        while (x % d == 0) {
            e[d] += sgn;
            x /= d;
        }
    }
    if (x > 1) e[x] += sgn;
}

/* Fuss-Catalan number binomial(p*m, m)/((p-1)*m+1), computed through its
   prime factorization so no intermediate exceeds the result. */
static seq_t A121277_fuss(idx_t p, idx_t m)
{
    idx_t top, v, q;
    int *e;
    seq_t r = 1;
    if (m <= 1) return 1;
    top = p * m;
    e = (int *)calloc((size_t)(top + 1), sizeof(int));
    for (v = top - m + 2; v <= top; ++v) A121277_addfac(v, e, 1);
    for (v = 2; v <= m; ++v) A121277_addfac(v, e, -1);
    for (q = 2; q <= top; ++q) {
        int c;
        for (c = 0; c < e[q]; ++c) r *= (seq_t)q;
    }
    free(e);
    return r;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t k;
    for (k = 0; k <= n; ++k) {
        s += A121277_fuss(k + 2, n - k);
    }
    return s;
}
