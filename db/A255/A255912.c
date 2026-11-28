/*
 * A255912  O.g.f.: exp( Sum_{n>=1} A000364(2*n)*x^n/n ), where A000364 is the
 *          Euler numbers.
 * https://oeis.org/A255912
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=1, n*a(n) = Sum_{k=1..n} A000364(2k)*a(n-k), i.e. O.g.f.
 *            exp(Sum_{n>=1} A000364(2n)*x^n/n)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 6, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 11 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A000364_vals = NULL;
static idx_t A000364_have = 0;

static seq_t A000364_a(idx_t n) {
    if (n < A000364_have)
        return A000364_vals[n];

    idx_t N = n;
    if (N < 2 * A000364_have) N = 2 * A000364_have;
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
            R[m / 2] = p[m];
    }

    mem_free(p);
    mem_free(q);
    if (A000364_vals != NULL) mem_free(A000364_vals);
    A000364_vals = R;
    A000364_have = N + 1;
    return A000364_vals[n];
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    size_t cnt = (size_t)n;
    seq_t *c = mem_new(seq_t, cnt + 1);
    seq_t *r = mem_new(seq_t, cnt + 1);
    (void)A000364_a(2 * n);
    for (idx_t k = 1; k <= n; k++)
        c[(size_t)k] = A000364_a(2 * k);
    r[0] = 1;
    for (idx_t m = 1; m <= n; m++) {
        seq_t s = 0;
        for (idx_t k = 1; k <= m; k++)
            s += c[(size_t)k] * r[(size_t)(m - k)];
        r[(size_t)m] = s / (seq_t)m;
    }
    seq_t res = r[cnt];
    mem_free(c);
    mem_free(r);
    return res;
}
