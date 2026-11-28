/*
 * A331612  E.g.f.: exp(1 / (2 - sec(x)) - 1) (even powers only).
 * https://oeis.org/A331612
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} binomial(2*n-1,2*k-1) * A002114(k)
 *            * a(n-k), with A002114(n) = Sum_{j=1..n-1}
 *            (-1)^(j+1)*binomial(2n,2j)*2*A002114(n-j) + (-1)^(n+1),
 *            A002114(1) = 1
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static void A331612_step(seq_t *row, idx_t m) {
    /* row m -> row m+1 in place; row[m+1] is 0 beforehand */
    for (idx_t i = m + 1; i >= 1; i--) row[i] += row[i - 1];
}

seq_t a(idx_t n) {
    idx_t m, k, j, i;
    idx_t len = 2 * n + 4;
    seq_t *r = mem_new(seq_t, (size_t)len);
    seq_t *t = mem_new(seq_t, (size_t)len);
    seq_t *H = mem_new(seq_t, (size_t)(n + 2));
    seq_t *A = mem_new(seq_t, (size_t)(n + 2));
    seq_t result;

    A[0] = 1;
    r[0] = 1;
    if (n >= 1) {
        A331612_step(r, 0);          /* row 1 */
    }
    for (m = 1; m <= n; m++) {
        /* r holds row 2m-1 */
        for (i = 0; i < len; i++) t[i] = r[i];
        A331612_step(t, 2 * m - 1);  /* t = row 2m */
        {
            seq_t pos = 0, neg = 0;
            for (j = 1; j < m; j++) {
                seq_t v = t[2 * j] * H[m - j] * 2;
                if (j & 1) pos += v; else neg += v;
            }
            if (m & 1) pos += 1; else neg += 1;
            H[m] = pos - neg;
        }
        {
            seq_t s = 0;
            for (k = 1; k <= m; k++) {
                s += r[2 * k - 1] * H[k] * A[m - k];
            }
            A[m] = s;
        }
        /* advance r to row 2m+1 */
        for (i = 0; i < len; i++) r[i] = t[i];
        A331612_step(r, 2 * m);
    }
    result = A[n];
    mem_free(r);
    mem_free(t);
    mem_free(H);
    mem_free(A);
    return result;
}
