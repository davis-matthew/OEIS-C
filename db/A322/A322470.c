/*
 * A322470  Expansion of e.g.f. 1/(1 + log(1 + x)/(1 + log(1 + x)^2/(1 + log(1
 *          + x)^3/(1 + ...)))), a continued fraction.
 * https://oeis.org/A322470
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} Stirling1(n,k)*A007325(k)*k! (signed
 *            Stirling numbers of the first kind)
 * Range:     i8 n <= 4, i16 n <= 6, i32 n <= 11, i64 n <= 17, i128 n <= 30,
 *            big any n
 * Validated: full, pass, 417 terms through n = 416 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    long long N = (long long)n;
    long long k, m, j;
    int *nc = (int *)calloc((size_t)N + 1, sizeof(int));
    int *dc = (int *)calloc((size_t)N + 1, sizeof(int));
    seq_t *c = mem_new(seq_t, (size_t)N + 1);
    seq_t *s = mem_new(seq_t, (size_t)N + 1);
    seq_t result = 0;
    seq_t fact = 1;

    /* numerator: sum_{k in Z} (-1)^k x^(k(5k+3)/2) */
    for (k = 0;; k++) {
        long long e1 = k * (5 * k + 3) / 2;
        long long e2 = k * (5 * k - 3) / 2;
        int sg = (k % 2 == 0) ? 1 : -1;
        if (e1 > N && e2 > N) break;
        if (e1 <= N) nc[e1] += sg;
        if (k > 0 && e2 <= N) nc[e2] += sg;
    }
    /* denominator: sum_{k in Z} (-1)^k x^(k(5k+1)/2) */
    for (k = 0;; k++) {
        long long e1 = k * (5 * k + 1) / 2;
        long long e2 = k * (5 * k - 1) / 2;
        int sg = (k % 2 == 0) ? 1 : -1;
        if (e1 > N && e2 > N) break;
        if (e1 <= N) dc[e1] += sg;
        if (k > 0 && e2 <= N) dc[e2] += sg;
    }
    /* c[m] = A007325(m) */
    for (m = 0; m <= N; m++) {
        seq_t v = nc[m];
        for (j = 1; j <= m; j++) {
            if (dc[j] != 0) v -= c[m - j] * dc[j];
        }
        c[m] = v;
    }

    /* signed Stirling first kind row n, in place */
    s[0] = 1;
    for (m = 1; m <= N; m++) {
        for (k = m; k >= 1; k--) {
            s[k] = s[k - 1] - (seq_t)(m - 1) * s[k];
        }
        s[0] = 0;
    }

    for (k = 0; k <= N; k++) {
        if (k > 0) fact *= (seq_t)k;
        result += s[k] * c[k] * fact;
    }

    free(nc);
    free(dc);
    mem_free(c);
    mem_free(s);
    return result;
}
