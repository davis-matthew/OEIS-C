/*
 * A027259  a(n) = Sum_{k=0..2n-2} T(n,k) * T(n,k+2), with T given by A025177.
 * https://oeis.org/A027259
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-2} T(n,k)*T(n,k+2), where T(n,k) =
 *            [x^k](1+x+x^2)^n - [x^(k-1)](1+x+x^2)^(n-1) (A025177 row n,
 *            k=0..2n)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 21, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t len = (size_t)(2 * n + 3);
    seq_t *P = mem_new(seq_t, len);
    seq_t *Q = mem_new(seq_t, len);
    seq_t *T = mem_new(seq_t, len);
    size_t i, k;
    P[0] = 1;
    /* build row n-1 of the trinomial triangle in P */
    for (i = 1; i + 1 <= (size_t)n; i++) {
        for (k = 2 * i; k >= 2; k--)
            P[k] = P[k] + P[k - 1] + P[k - 2];
        P[1] = P[1] + P[0];
    }
    /* row n in Q from P */
    for (k = 0; k <= 2 * (size_t)n; k++) {
        seq_t v = P[k];
        if (k >= 1) v = v + P[k - 1];
        if (k >= 2) v = v + P[k - 2];
        Q[k] = v;
    }
    for (k = 0; k <= 2 * (size_t)n; k++) {
        seq_t v = Q[k];
        if (k >= 1) v = v - P[k - 1];
        T[k] = v;
    }
    seq_t sum = 0;
    for (k = 0; k + 2 <= 2 * (size_t)n; k++)
        sum += T[k] * T[k + 2];
    mem_free(P);
    mem_free(Q);
    mem_free(T);
    return sum;
}
