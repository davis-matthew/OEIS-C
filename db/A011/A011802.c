/*
 * A011802  Duplicate of A007065.
 * https://oeis.org/A011802
 *
 * Offset:    -1    (a(-1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A007065(n); duplicate of A007065 (counts M-sequences on
 *            at most 5 variables with max degree <= n, via a DP over Macaulay
 *            tuples). a(-1)=1, a(0)=2
 * Range:     i8 n <= 2, i16 n <= 4, i32 n <= 7, i64 n <= 9, i128 n <= 9,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 9 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A007065_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A007065_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t A007065_a(idx_t n)
{
    if (n <= -1) return (seq_t)1;
    if (n == 0) return (seq_t)2;

    long long N = (long long)(n + 1) * (n + 2) / 2 * (n + 3) / 3 * (n + 4) / 4;
    seq_t *f = A007065_alloc_zero((idx_t)N);
    seq_t top = 1;
    long long k, c3, c2, c1, c0;

    k = 0;
    for (c3 = n; c3 >= 0; c3--)
        for (c2 = n - c3; c2 >= 0; c2--)
            for (c1 = n - c3 - c2; c1 >= 0; c1--)
                for (c0 = n - c3 - c2 - c1; c0 >= 0; c0--) {
                    if (c3 + c2 + c1 + c0 <= 1) f[k] = 1;
                    k++;
                }

    for (idx_t d = 1; d < n; d++) {
        seq_t S = 0;
        k = 0;
        for (c3 = n; c3 >= 0; c3--)
            for (c2 = n - c3; c2 >= 0; c2--)
                for (c1 = n - c3 - c2; c1 >= 0; c1--)
                    for (c0 = n - c3 - c2 - c1; c0 >= 0; c0--) {
                        long long s = c3 + c2 + c1 + c0;
                        if (s <= d) S += f[k];
                        if (s <= d + 1) f[k] = S + top;
                        k++;
                    }
    }

    seq_t res = 1;
    res += top;
    for (k = 0; k < N; k++) res += f[k];
    A007065_release(f, (idx_t)N);
    return res;
}

seq_t a(idx_t n)
{
    return A007065_a(n);
}
