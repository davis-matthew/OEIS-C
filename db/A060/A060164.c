/*
 * A060164  Number of orbits of length n under the map whose periodic points
 *          are counted by A000364.
 * https://oeis.org/A060164
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (1/n)*Sum_{d|n} mu(d)*A000364(n/d)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 12, u128 n <= 19,
 *            big any n
 * Validated: full, pass, 243 terms through n = 243 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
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

static int A060164_mu(idx_t m) {
    int r = 1;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

seq_t a(idx_t n) {
    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d <= n; d++) {
        if (n % d != 0) continue;
        int mu = A060164_mu(d);
        if (mu == 0) continue;
        seq_t v = A000364_a(n / d);
        if (mu > 0) pos += v; else neg += v;
    }
    return (pos - neg) / (seq_t)n;
}
