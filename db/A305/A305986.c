/*
 * A305986  Expansion of e.g.f. Product_{k>=1} 1/(1 - (exp(x) - 1)^k/k).
 * https://oeis.org/A305986
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} Stirling2(n,k)*A007841(k), where A007841 has
 *            e.g.f. Product_{m>=1} 1/(1-x^m/m)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 421 terms through n = 420 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t len = (size_t)n + 1;
    seq_t *B = mem_new(seq_t, len);
    seq_t *T = mem_new(seq_t, len);
    B[0] = 1;
    seq_t fact = 1; /* (m-1)! */
    for (idx_t m = 1; m <= n; m++) {
        seq_t coef = fact;
        for (idx_t k = m; k <= n; k++) {
            if (k > m) coef = coef * (seq_t)k / (seq_t)(k - m);
            B[k] += coef * B[k - m];
        }
        fact *= (seq_t)m;
    }
    /* Stirling numbers of the second kind, row n */
    T[0] = 1;
    for (idx_t i = 1; i <= n; i++) {
        for (idx_t j = i; j >= 1; j--) {
            T[j] = (seq_t)j * T[j] + T[j - 1];
        }
        T[0] = 0;
    }
    seq_t res = 0;
    for (idx_t k = 0; k <= n; k++) res += T[k] * B[k];
    mem_free(B);
    mem_free(T);
    return res;
}
