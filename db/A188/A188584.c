/*
 * A188584  Numerator in first column of matrix exponential of A175992.
 * https://oeis.org/A188584
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of f(n), where f(n) = Sum_{k>=1} c_k(n)/k!,
 *            c_k(n) = number of ordered factorizations of n into k factors >
 *            1 (f(1)=1); i.e. the Dirichlet series Sum f(n)/n^s =
 *            exp(zeta(s)-1), which is column 1 of exp(A175992)
 * Range:     u8 n <= 15, u16 n <= 95, u32 n <= 95, u64 n <= 95, u128 n <= 95,
 *            big any n
 * Validated: partial, pass, 95 terms through n = 95 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    /* collect divisors */
    size_t cap = 16, m = 0;
    idx_t *dv = (idx_t *)malloc(cap * sizeof(idx_t));
    for (idx_t i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            idx_t j = n / i;
            if (m + 2 > cap) {
                cap *= 2;
                dv = (idx_t *)realloc(dv, cap * sizeof(idx_t));
            }
            dv[m++] = i;
            if (j != i) dv[m++] = j;
        }
    }
    /* insertion sort */
    for (size_t i = 1; i < m; i++) {
        idx_t v = dv[i];
        size_t j = i;
        while (j > 0 && dv[j - 1] > v) { dv[j] = dv[j - 1]; j--; }
        dv[j] = v;
    }

    const size_t W = 65;
    seq_t *g = mem_new(seq_t, m * W);
    g[0] = 1;
    for (size_t j = 1; j < m; j++) {
        for (size_t i = 0; i < j; i++) {
            if (dv[j] % dv[i] == 0) {
                for (size_t k = 1; k < W; k++)
                    g[j * W + k] += g[i * W + k - 1];
            }
        }
    }

    seq_t P = 0, fact = 1;
    size_t last = m - 1;
    for (size_t k = 1; k < W; k++) {
        seq_t c = g[last * W + k];
        if (c == 0 && k > 1 && g[last * W + k - 1] == 0) break;
        fact = fact * (seq_t)k;
        P = P * (seq_t)k + c;
    }
    seq_t gg = gcd(P, fact);
    seq_t res = P / gg;

    mem_free(g);
    free(dv);
    return res;
}
