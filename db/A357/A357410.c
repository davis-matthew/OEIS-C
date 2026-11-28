/*
 * A357410  a(n) is the number of covering relations in the poset P of n X n
 *          idempotent matrices over GF(2) ordered by A <= B if and only if AB
 *          = BA = A.
 * https://oeis.org/A357410
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n-1} |GL_n(2)|/(|GL_i(2)|*|GL_{n-1-i}(2)|),
 *            i.e. coefficient of x^n/A002884(n) in x*(Sum_{n>=0}
 *            x^n/A002884(n))^2; with j=n-1-i each term is [n,i]_2 *
 *            2^(i*(n-i)) * 2^j * (2^(j+1)-1), a(0)=0
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static inline seq_t a357410_shift(seq_t v, unsigned long long s)
{
    if (sizeof(seq_t) <= 16 && s >= (unsigned long long)(sizeof(seq_t) * 8))
        return (seq_t)0;
    return v << s;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 1);
    if (!row)
        return (seq_t)0;

    /* Gaussian binomials [n,k]_2 for k=0..n, built in place */
    row[0] = (seq_t)1;
    for (size_t m = 1; m <= N; ++m) {
        for (size_t k = m; k >= 1; --k) {
            row[k] = row[k] + a357410_shift(row[k - 1], (unsigned long long)(m - k));
        }
    }

    seq_t sum = (seq_t)0;
    for (size_t i = 0; i < N; ++i) {
        unsigned long long j = (unsigned long long)(N - 1 - i);
        unsigned long long e = (unsigned long long)i * (unsigned long long)(N - i) + j;
        seq_t t = a357410_shift(row[i], e);
        seq_t f = a357410_shift((seq_t)1, j + 1) - (seq_t)1;
        sum += t * f;
    }

    mem_free(row);
    return sum;
}
