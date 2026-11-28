/*
 * A091139  Row sums of triangle A091063.
 * https://oeis.org/A091139
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   A(x) = 1/(1 - x*g(x)), g(x) = sum_{k>=0} A075834(k+1) x^k, i.e.
 *            a(0) = 1, a(n) = Sum_{k=1..n} A075834(k)*a(n-k), where
 *            A075834(0)=A075834(1)=1, A075834(n) = (n-1)*A075834(n-1) +
 *            Sum_{j=2..n-2} (j-1)*A075834(j)*A075834(n-j)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *h = mem_new(seq_t, N + 1);
    seq_t *c = mem_new(seq_t, N + 1);
    if (!h || !c) abort();

    /* h[i] = A075834(i) */
    for (size_t i = 0; i <= N; ++i) {
        if (i < 3) {
            h[i] = 1;
        } else {
            seq_t s = (seq_t)(i - 1) * h[i - 1];
            for (size_t j = 2; j + 2 <= i; ++j)
                s += (seq_t)(j - 1) * h[j] * h[i - j];
            h[i] = s;
        }
    }

    c[0] = 1;
    for (size_t m = 1; m <= N; ++m) {
        seq_t s = 0;
        for (size_t k = 1; k <= m; ++k)
            s += h[k] * c[m - k];
        c[m] = s;
    }
    seq_t r = c[N];
    mem_free(h);
    mem_free(c);
    return r;
}
