/*
 * A091268  Number of orbits of length n under the map whose periodic points
 *          are counted by A061685.
 * https://oeis.org/A091268
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n)*Sum_{d|n} mu(d)*b(n/d), b(m) = A061685(m) with
 *            A061685(0)=1, A061685(m) = (1/m)*Sum_{k=0}^{m-1}
 *            binomial(m,k)^4*(m-k)*A061685(k)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 9, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static int A091268_mu(idx_t m)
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

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *b = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 2);
    b[0] = 1;
    row[0] = 1;
    for (size_t m = 1; m <= N; ++m) {
        /* update Pascal row to row m */
        row[m] = 1;
        for (size_t k = m - 1; k >= 1; --k) row[k] = row[k] + row[k - 1];
        seq_t sum = 0;
        for (size_t k = 0; k < m; ++k) {
            seq_t bn = row[k];
            bn = bn * bn;
            bn = bn * bn;
            sum = sum + bn * (seq_t)(m - k) * b[k];
        }
        b[m] = sum / (seq_t)m;
    }
    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d <= n; ++d) {
        if (n % d) continue;
        int mu = A091268_mu(d);
        if (mu > 0) pos = pos + b[(size_t)(n / d)];
        else if (mu < 0) neg = neg + b[(size_t)(n / d)];
    }
    seq_t res = (pos - neg) / (seq_t)n;
    mem_free(b);
    mem_free(row);
    return res;
}
