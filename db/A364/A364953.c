/*
 * A364953  a(n) = A364952(A005940(1+n)), where A364952 is Dirichlet inverse
 *          of A364557, which is Möbius transform of A005941 [the inverse
 *          permutation of A005940].
 * https://oeis.org/A364953
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A364952(A005940(1+n)); A364952 is the Dirichlet inverse
 *            of A364557 (A364557(m) = 2^(max(#2s-1,0) + Sum_{odd p^e||m}(e-1)
 *            + pi(max odd prime)-1)). Computed on the divisor lattice of N =
 *            A005940(1+n) in exponent-vector form: f(1)=1, f(d) = -Sum_{c|d,
 *            c<d} A364557(d/c) f(c)
 * Range:     i8 n <= 39, i16 n <= 207, i32 n <= 1871, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   mem, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    /* exponents of prime(i) in A005940(n+1) */
    int e[72];
    for (int i = 0; i < 72; i++) e[i] = 0;
    idx_t m = n;
    int i = 1;
    while (m > 0) {
        if (m & 1) { e[i]++; m = (m - 1) / 2; }
        else { m /= 2; i++; }
    }
    int K = 0;
    int pk[72], ex[72];
    for (int j = 1; j < 72; j++)
        if (e[j] > 0) { pk[K] = j; ex[K] = e[j]; K++; }
    if (K == 0) return 1;

    size_t D = 1;
    for (int j = 0; j < K; j++) D *= (size_t)(ex[j] + 1);

    int *dig = (int *)malloc(D * (size_t)K * sizeof(int));
    for (size_t t = 0; t < D; t++) {
        size_t r = t;
        for (int j = 0; j < K; j++) {
            dig[t * K + j] = (int)(r % (size_t)(ex[j] + 1));
            r /= (size_t)(ex[j] + 1);
        }
    }

    /* bt[u] = A364557 of the divisor with exponent vector dig[u] */
    seq_t *bt = mem_new(seq_t, D);
    for (size_t u = 0; u < D; u++) {
        idx_t exponent = 0;
        int maxk = 0;
        for (int j = 0; j < K; j++) {
            int d = dig[u * K + j];
            if (d > 0) {
                exponent += (idx_t)(d - 1);
                if (pk[j] > 1) maxk = pk[j];
            }
        }
        if (maxk > 0) exponent += (idx_t)(maxk - 1);
        bt[u] = pow2(exponent);
    }

    seq_t *f = mem_new(seq_t, D);
    f[0] = 1;
    for (size_t t = 1; t < D; t++) {
        seq_t s = 0;
        const int *dt = dig + t * K;
        for (size_t c = 0; c < t; c++) {
            const int *dc = dig + c * K;
            bool ok = true;
            for (int j = 0; j < K; j++)
                if (dc[j] > dt[j]) { ok = false; break; }
            if (ok) s += bt[t - c] * f[c];
        }
        f[t] = -s;
    }
    seq_t res = f[D - 1];
    mem_free(f);
    mem_free(bt);
    free(dig);
    return res;
}
