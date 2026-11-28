/*
 * A006140  Erroneous version of A003406.
 * https://oeis.org/A006140
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A003406(n) for n != 2, a(2) = -2 (the erroneous term of
 *            this dead entry); A003406 has g.f. R(x) = 1 + Sum_{k>=1}
 *            x^(k(k+1)/2) / Product_{j=1..k} (1+x^j), evaluated in nested
 *            form modulo 2^64
 * Range:     i8 n <= 19, i16 n <= 19, i32 n <= 19, i64 n <= 19, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *A003406_tab = NULL;
static idx_t A003406_cap = 0;

static void A003406_build(idx_t N) {
    uint64_t *f = (uint64_t *)calloc((size_t)(N + 1), sizeof(uint64_t));
    uint64_t *g = (uint64_t *)calloc((size_t)(N + 1), sizeof(uint64_t));
    idx_t K = 0, i, k;
    f[0] = 1;
    while ((K + 1) * (K + 2) / 2 <= N) K++;
    for (k = K; k >= 1; k--) {
        uint64_t *t;
        for (i = 0; i < k && i <= N; i++) g[i] = 0;
        for (i = k; i <= N; i++) g[i] = f[i - k] - g[i - k];
        g[0] += 1;
        t = f; f = g; g = t;
    }
    free(g);
    free(A003406_tab);
    A003406_tab = f;
    A003406_cap = N + 1;
}

static seq_t A003406_a(idx_t n) {
    if (n >= A003406_cap) {
        idx_t N = A003406_cap * 2;
        if (N < 1024) N = 1024;
        if (N < n) N = n;
        A003406_build(N);
    }
    return (seq_t)(int64_t)A003406_tab[n];
}

seq_t a(idx_t n) {
    /* The erroneous entry differs from A003406 only in the term a(2). */
    if (n == 2) return (seq_t)(-2);
    return A003406_a(n);
}
