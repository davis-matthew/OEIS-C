/*
 * A338400  Inverse boustrophedon transform of the partition numbers.
 * https://oeis.org/A338400
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} (-1)^(n-k) * binomial(n,k) * A000111(n-k) *
 *            A000041(k)
 * Range:     i8 n <= 6, i16 n <= 9, i32 n <= 15, i64 n <= 23, i128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A338400_euler(size_t n)
{
    size_t k, j;
    seq_t *e = mem_new(seq_t, n + 2);
    seq_t *prev = mem_new(seq_t, n + 2);
    seq_t *cur = mem_new(seq_t, n + 2);
    seq_t *t;
    prev[0] = 1;
    e[0] = 1;
    for (k = 1; k <= n; k++) {
        cur[0] = 0;
        for (j = 1; j <= k; j++) {
            cur[j] = cur[j - 1];
            cur[j] += prev[k - j];
        }
        e[k] = cur[k];
        t = prev; prev = cur; cur = t;
    }
    mem_free(prev);
    mem_free(cur);
    return e;
}

static seq_t *A338400_parts(size_t n)
{
    size_t m, k;
    seq_t *p = mem_new(seq_t, n + 2);
    p[0] = 1;
    for (m = 1; m <= n; m++) {
        seq_t pos = 0, neg = 0;
        for (k = 1;; k++) {
            size_t g1 = k * (3 * k - 1) / 2;
            size_t g2 = k * (3 * k + 1) / 2;
            if (g1 > m) break;
            if (k & 1) {
                pos += p[m - g1];
                if (g2 <= m) pos += p[m - g2];
            } else {
                neg += p[m - g1];
                if (g2 <= m) neg += p[m - g2];
            }
        }
        p[m] = pos - neg;
    }
    return p;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n, k;
    seq_t *e = A338400_euler(N);
    seq_t *p = A338400_parts(N);
    seq_t c = 1;
    seq_t sum = 0;
    for (k = 0; k <= N; k++) {
        seq_t term = c * e[N - k] * p[k];
        if ((N - k) & 1) sum -= term;
        else sum += term;
        c = c * (seq_t)(N - k) / (seq_t)(k + 1);
    }
    mem_free(e);
    mem_free(p);
    return sum;
}
