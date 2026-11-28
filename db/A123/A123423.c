/*
 * A123423  Duplicate of A005195.
 * https://oeis.org/A123423
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = number of forests with n unlabeled nodes = Euler
 *            transform of A000055 (unrooted trees). Rooted trees: r(1) = 1,
 *            r(m+1) = (1/m) * Sum_{k=1..m} (Sum_{d|k} d*r(d)) * r(m-k+1).
 *            Trees: t(m) = r(m) - (Sum_{k=1..m-1} r(k)*r(m-k) - [m
 *            even]*r(m/2)) / 2. Forests: b(0) = 1, b(m) = (1/m) *
 *            Sum_{k=1.....
 * Range:     i8 n <= 6, i16 n <= 10, i32 n <= 10, i64 n <= 10, i128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *r  = mem_new(seq_t, N + 2);
    seq_t *cr = mem_new(seq_t, N + 2);
    seq_t *t  = mem_new(seq_t, N + 2);
    seq_t *ct = mem_new(seq_t, N + 2);
    seq_t *b  = mem_new(seq_t, N + 2);
    size_t m, k, d;
    seq_t res;

    /* rooted trees */
    r[1] = 1;
    for (m = 1; m < N; m++) {
        seq_t s = 0;
        /* cr[m] needs r[1..m], available now */
        cr[m] = 0;
        for (d = 1; d <= m; d++)
            if (m % d == 0) cr[m] += r[d] * (idx_t)d;
        for (k = 1; k <= m; k++)
            s += cr[k] * r[m - k + 1];
        r[m + 1] = s / (idx_t)m;
    }

    /* unrooted trees */
    for (m = 1; m <= N; m++) {
        seq_t s = 0;
        for (k = 1; k < m; k++)
            s += r[k] * r[m - k];
        if (m % 2 == 0) s -= r[m / 2];
        t[m] = r[m] - s / 2;
    }

    /* Euler transform -> forests */
    for (k = 1; k <= N; k++) {
        ct[k] = 0;
        for (d = 1; d <= k; d++)
            if (k % d == 0) ct[k] += t[d] * (idx_t)d;
    }
    b[0] = 1;
    for (m = 1; m <= N; m++) {
        seq_t s = 0;
        for (k = 1; k <= m; k++)
            s += ct[k] * b[m - k];
        b[m] = s / (idx_t)m;
    }

    res = b[N];
    mem_free(r);
    mem_free(cr);
    mem_free(t);
    mem_free(ct);
    mem_free(b);
    return res;
}
