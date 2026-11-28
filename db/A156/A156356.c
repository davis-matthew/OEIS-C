/*
 * A156356  Numerator of Euler(n, 5/13).
 * https://oeis.org/A156356
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, frac
 * Formula:   E(n,x) = Sum_{j=1..n+1} binomial(n+1,j)*G(j)*x^(n+1-j)/(n+1), G
 *            = Genocchi numbers (G(1)=1, G(2k)=(-1)^k*|G(2k)|, odd G(j>1)=0,
 *            |G(2k+2)| = Gandhi polynomial A_k(1) with A_1(x)=1,
 *            A_{k+1}(x)=(x+1)^2*A_k(x+1)-x^2*A_k(x)). W = Sum_{j=1..n+1}
 *            binomial(n+1,j)*G(j)*5^(n+1-j)*13^(j-1), so Euler(n,5/13)...
 * Range:     i8 n <= 2, i16 n <= 3, i32 n <= 7, i64 n <= 13, i128 n <= 23,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    int m = (int)n + 1;
    int T = m / 2 - 1;
    int i, j, x, r;
    seq_t *G = mem_new(seq_t, m + 2);
    seq_t *row = mem_new(seq_t, m + 2);
    seq_t *p5 = mem_new(seq_t, m + 2);
    seq_t *p13 = mem_new(seq_t, m + 2);

    /* signed Genocchi numbers G[1..m] */
    G[1] = 1;
    if (m >= 2) G[2] = -1;
    if (T >= 1) {
        seq_t *v = mem_new(seq_t, T + 2);
        for (x = 1; x <= T; x++) v[x] = 1;
        for (i = 1; i <= T; i++) {
            seq_t g = v[1];
            if ((i + 1) % 2 == 1) G[2 * i + 2] = -g;
            else G[2 * i + 2] = g;
            if (i < T) {
                for (x = 1; x <= T - i; x++) {
                    seq_t c1 = (seq_t)(x + 1);
                    seq_t c0 = (seq_t)x;
                    v[x] = c1 * c1 * v[x + 1] - c0 * c0 * v[x];
                }
            }
        }
        mem_free(v);
    }

    /* binomial row C(m, j) via Pascal */
    row[0] = 1;
    for (r = 1; r <= m; r++)
        for (j = r; j >= 1; j--) row[j] += row[j - 1];

    p5[0] = 1;
    p13[0] = 1;
    for (i = 1; i <= m; i++) {
        p5[i] = p5[i - 1] * 5;
        p13[i] = p13[i - 1] * 13;
    }

    seq_t W = 0;
    for (j = 1; j <= m; j++) {
        if (G[j] != 0) W += row[j] * G[j] * p5[m - j] * p13[j - 1];
    }

    seq_t aw = W < 0 ? -W : W;
    seq_t g = gcd(aw, (seq_t)m);
    if (g < 0) g = -g;
    if (g == 0) g = 1;
    seq_t res = W / g;

    mem_free(G);
    mem_free(row);
    mem_free(p5);
    mem_free(p13);
    return res;
}
