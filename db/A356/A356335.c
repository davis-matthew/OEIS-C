/*
 * A356335  Expansion of e.g.f. ( Product_{k>0} 1/(1-x^k) )^(1/(1-x)).
 * https://oeis.org/A356335
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} A356010(k) * binomial(n-1,k-1) *
 *            a(n-k), with A356010(k) = k! * Sum_{j=1..k} floor(k/j)/j
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t A356335_a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *sg = mem_new(seq_t, N + 2);
    seq_t *f = mem_new(seq_t, N + 2);   /* A356010(k) */
    seq_t *av = mem_new(seq_t, N + 2);
    seq_t *row = mem_new(seq_t, N + 2);
    size_t i, j, m, k;
    seq_t res;

    for (i = 1; i <= N; ++i)
        for (j = i; j <= N; j += i)
            sg[j] += (seq_t)i;

    /* S(k) = k*S(k-1) + sigma(k)*(k-1)! */
    {
        seq_t S = 0, fact = 1; /* fact = (k-1)! */
        for (k = 1; k <= N; ++k) {
            S = (seq_t)k * S + sg[k] * fact;
            f[k] = S;
            fact *= (seq_t)k;
        }
    }

    av[0] = 1;
    row[0] = 1; /* binomial row 0 */
    for (m = 1; m <= N; ++m) {
        seq_t sum = 0;
        for (k = 1; k <= m; ++k)
            sum += f[k] * row[k - 1] * av[m - k];
        av[m] = sum;
        for (i = m; i >= 1; --i)
            row[i] += row[i - 1];
    }
    res = av[N];
    mem_free(sg);
    mem_free(f);
    mem_free(av);
    mem_free(row);
    return res;
}

seq_t a(idx_t n)
{
    return A356335_a(n);
}
