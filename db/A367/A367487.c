/*
 * A367487  Expansion of e.g.f. 1/(4 - 3*exp(x))^(x/2).
 * https://oeis.org/A367487
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = (1/2) * Sum_{k=1..n} A367490(k) *
 *            binomial(n-1,k-1) * a(n-k), where A367490(k) = k *
 *            Sum_{j=1..k-1} 3^j * (j-1)! * Stirling2(k-1,j)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 15, u128 n <= 25,
 *            big any n
 * Validated: full, pass, 373 terms through n = 372 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A367490_half(idx_t k, seq_t *S)
{
    /* S holds Stirling2(k-1, .); returns A367490(k)/2 (A367490(k) is even for k >= 2) */
    seq_t sum = (seq_t)0;
    seq_t pw = (seq_t)1;
    seq_t fact = (seq_t)1;
    for (idx_t j = 1; j + 1 <= k; ++j) {
        pw = pw * (seq_t)3;
        sum += S[j] * pw * fact;
        fact = fact * (seq_t)j;
    }
    if (k % 2 == 0)
        return (seq_t)(k / 2) * sum;
    return (seq_t)k * (sum / 2);
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *h = mem_new(seq_t, N + 2);
    seq_t *S = mem_new(seq_t, N + 2);
    seq_t *c = mem_new(seq_t, N + 2);
    seq_t *av = mem_new(seq_t, N + 2);

    /* half of A367490(k) for k = 1..n */
    S[0] = (seq_t)1;
    for (idx_t k = 1; k <= n; ++k) {
        idx_t m = k - 1;
        if (m > 0) {
            for (idx_t j = m; j >= 1; --j)
                S[j] = (seq_t)j * S[j] + S[j - 1];
            S[0] = (seq_t)0;
        }
        h[k] = (k == 1) ? (seq_t)0 : A367490_half(k, S);
    }

    av[0] = (seq_t)1;
    c[0] = (seq_t)1;
    for (idx_t m = 1; m <= n; ++m) {
        seq_t sum = (seq_t)0;
        for (idx_t k = 1; k <= m; ++k)
            sum += h[k] * c[k - 1] * av[m - k];
        av[m] = sum;
        for (idx_t i = m; i >= 1; --i)
            c[i] += c[i - 1];
    }
    seq_t res = av[n];
    mem_free(h);
    mem_free(S);
    mem_free(c);
    mem_free(av);
    return res;
}
