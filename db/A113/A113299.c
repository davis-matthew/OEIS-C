/*
 * A113299  Expansion of solution to an algebraic functional equation.
 * https://oeis.org/A113299
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   A(x) = B(x)/(1 - 2*B(x)) where B(x) = g.f. of A093126, i.e. B(x)
 *            = x/(1 - x - W(x^2)) with W = g.f. of A001190; a(n) = b(n) +
 *            2*Sum_{k=1..n-1} b(k)*a(n-k), b(n) = b(n-1) +
 *            Sum_{k=1..floor(n/2)} W(k)*b(n-2k), b(0)=0, b(1)=1
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 19, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t N = (size_t)n;
    size_t H = N / 2 + 1;
    seq_t *w = mem_new(seq_t, H + 1);
    seq_t *b = mem_new(seq_t, N + 2);
    seq_t *r = mem_new(seq_t, N + 2);

    w[1] = 1;
    for (size_t m = 2; m <= H; m++) {
        seq_t s = 0;
        for (size_t i = 1; i < m; i++) s += w[i] * w[m - i];
        if ((m & 1) == 0) s += w[m / 2];
        w[m] = s / 2;
    }

    b[0] = 0;
    b[1] = 1;
    for (size_t i = 2; i <= N; i++) {
        seq_t s = b[i - 1];
        for (size_t k = 1; k <= i / 2; k++) s += w[k] * b[i - 2 * k];
        b[i] = s;
    }

    for (size_t i = 1; i <= N; i++) {
        seq_t s = 0;
        for (size_t k = 1; k < i; k++) s += b[k] * r[i - k];
        r[i] = b[i] + 2 * s;
    }

    seq_t res = r[N];
    mem_free(w);
    mem_free(b);
    mem_free(r);
    return res;
}
