/*
 * A354412  Expansion of e.g.f. 1/(2 - exp(x))^(x/2).
 * https://oeis.org/A354412
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=2..n} h(k) * binomial(n-1,k-1) * a(n-k),
 *            where h(k) = A052862(k)/2 (h(2) = 1, h(k) = k*A000670(k-2) for k
 *            >= 3)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 12, u64 n <= 19, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A354412_a_impl(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t *f   = mem_new(seq_t, N + 2);   /* ordered Bell numbers */
    seq_t *h   = mem_new(seq_t, N + 2);   /* A052862(k)/2 */
    seq_t *a   = mem_new(seq_t, N + 2);
    seq_t res;
    size_t i, j, k, m;

    /* ordered Bell numbers f[0..N] via additive Pascal row */
    row[0] = 1;
    f[0] = 1;
    for (i = 1; i + 2 <= N + 1 && i <= N; i++) {
        for (j = i; j >= 1; j--) row[j] = row[j] + row[j - 1];
        seq_t s = 0;
        for (k = 0; k < i; k++) s = s + row[k] * f[k];
        f[i] = s;
    }
    for (k = 0; k <= N; k++) h[k] = 0;
    if (N >= 2) h[2] = 1;
    for (k = 3; k <= N; k++) h[k] = (seq_t)k * f[k - 2];

    /* reset row to Pascal row 0 */
    for (j = 0; j <= N + 1; j++) row[j] = 0;
    row[0] = 1;
    a[0] = 1;
    for (m = 1; m <= N; m++) {
        /* advance row to row m-1 */
        if (m >= 2) {
            for (j = m - 1; j >= 1; j--) row[j] = row[j] + row[j - 1];
        }
        seq_t s = 0;
        for (k = 2; k <= m; k++)
            s = s + h[k] * row[k - 1] * a[m - k];
        a[m] = s;
    }
    res = a[N];
    mem_free(row);
    mem_free(f);
    mem_free(h);
    mem_free(a);
    return res;
}

seq_t a(idx_t n)
{
    return A354412_a_impl(n);
}
