/*
 * A173226  Partial sums of A000364.
 * https://oeis.org/A173226
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{i=0..n} A000364(i), where A000364(i) = A000111(2i)
 *            computed via the Seidel-Entringer triangle
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A173226_vals = NULL;
static idx_t A173226_have = 0;

seq_t a(idx_t n) {
    if (n < A173226_have)
        return A173226_vals[n];

    idx_t N = n;
    if (N < 2 * A173226_have) N = 2 * A173226_have;
    if (N < 16) N = 16;
    idx_t M = 2 * N;

    seq_t *p = mem_new(seq_t, (size_t)(M + 2));
    seq_t *q = mem_new(seq_t, (size_t)(M + 2));
    seq_t *R = mem_new(seq_t, (size_t)(N + 1));

    p[0] = 1;
    R[0] = 1;
    for (idx_t m = 1; m <= M; m++) {
        q[0] = 0;
        for (idx_t k = 1; k <= m; k++)
            q[k] = q[k - 1] + p[m - k];
        seq_t *t = p; p = q; q = t;
        if ((m & 1) == 0)
            R[m / 2] = p[m] + R[m / 2 - 1];
    }

    mem_free(p);
    mem_free(q);
    if (A173226_vals != NULL) mem_free(A173226_vals);
    A173226_vals = R;
    A173226_have = N + 1;
    return A173226_vals[n];
}
