/*
 * A364575  a(n) = A364574(A005940(1+n)), where A364574 is the Dirichlet
 *          inverse of A005941 [the inverse permutation of A005940].
 * https://oeis.org/A364575
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = A364574(A005940(1+n)); A364574 is the Dirichlet inverse b
 *            of f = A005941 (b(1)=1, b(m) = -Sum_{d|m, d>1} f(d)*b(m/d)),
 *            computed over the divisor lattice of m from its exponent vector
 * Range:     i8 n <= 35, i16 n <= 179, i32 n <= 1871, i64 n <= 16383,
 *            i128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    /* exponents of prime(i) in A005940(n+1) */
    int ex[70];
    for (int i = 0; i < 70; i++) ex[i] = 0;
    idx_t m = n;
    int i = 1;
    while (m > 0) {
        if (m & 1) { ex[i]++; m = (m - 1) / 2; }
        else { m /= 2; i++; }
    }
    int pidx[70], rad[70];
    int K = 0;
    for (int k = 1; k < 70; k++) {
        if (ex[k] > 0) { pidx[K] = k; rad[K] = ex[k] + 1; K++; }
    }
    size_t D = 1;
    for (int k = 0; k < K; k++) D *= (size_t)rad[k];
    if (K == 0) return (seq_t)1;

    int *dig = (int *)malloc(D * (size_t)K * sizeof(int));
    for (size_t x = 0; x < D; x++) {
        size_t t = x;
        for (int k = 0; k < K; k++) {
            dig[x * K + k] = (int)(t % (size_t)rad[k]);
            t /= (size_t)rad[k];
        }
    }
    seq_t *f = mem_new(seq_t, D);
    seq_t *b = mem_new(seq_t, D);
    for (size_t x = 0; x < D; x++) {
        seq_t s = 1;
        int cnt = 0;
        for (int k = 0; k < K; k++) {
            for (int c = 0; c < dig[x * K + k]; c++) {
                int e = pidx[k] - 1 + cnt;
                seq_t p = 1;
                for (int q = 0; q < e; q++) p = p * 2;
                s += p;
                cnt++;
            }
        }
        f[x] = s;
    }
    b[0] = 1;
    for (size_t x = 1; x < D; x++) {
        seq_t sum = 0;
        for (size_t j = 1; j <= x; j++) {
            bool ok = true;
            for (int k = 0; k < K; k++) {
                if (dig[j * K + k] > dig[x * K + k]) { ok = false; break; }
            }
            if (ok) sum += f[j] * b[x - j];
        }
        b[x] = -sum;
    }
    seq_t res = b[D - 1];
    free(dig);
    mem_free(f);
    mem_free(b);
    return res;
}
