/*
 * A091201  Number of orbits of length n under the map whose periodic points
 *          are counted by A061688.
 * https://oeis.org/A091201
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n)*Sum_{d|n} mu(d)*b(n/d), where b(n) = A061688(n),
 *            A061688(n) = Sum_{m=1..n} A061688(n-m)*C(n-1,m-1)*C(n,m)^6,
 *            A061688(0) = 1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

/* Moebius function of a native index */
static int A091201_mu(idx_t m)
{
    int r = 1;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

/* B[c] = A061688(c) for c = 0..n, using Pascal rows for the binomials */
static seq_t * A091201_bell7(idx_t n)
{
    seq_t *B    = mem_new(seq_t, (size_t)n + 2);
    seq_t *prev = mem_new(seq_t, (size_t)n + 2);
    seq_t *cur  = mem_new(seq_t, (size_t)n + 2);
    B[0] = (seq_t)1;
    prev[0] = (seq_t)1;
    for (idx_t c = 1; c <= n; ++c) {
        cur[0] = (seq_t)1;
        for (idx_t k = 1; k <= c; ++k) cur[k] = prev[k - 1] + prev[k];
        seq_t sum = (seq_t)0;
        for (idx_t m = 1; m <= c; ++m) {
            seq_t x = cur[m];
            seq_t p = x * x;
            p = p * x;
            p = p * p;
            seq_t term = B[c - m] * prev[m - 1];
            sum += term * p;
        }
        B[c] = sum;
        for (idx_t k = 0; k <= c; ++k) prev[k] = cur[k];
    }
    mem_free(prev);
    mem_free(cur);
    return B;
}

seq_t a(idx_t n)
{
    seq_t *B = A091201_bell7(n);
    seq_t pos = (seq_t)0, neg = (seq_t)0;
    for (idx_t d = 1; d <= n; ++d) {
        if (n % d != 0) continue;
        int mu = A091201_mu(d);
        if (mu > 0) pos += B[n / d];
        else if (mu < 0) neg += B[n / d];
    }
    mem_free(B);
    return (pos - neg) / (seq_t)n;
}
