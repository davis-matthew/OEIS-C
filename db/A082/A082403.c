/*
 * A082403  E.g.f.: 1-1/B(x) where B(x) is e.g.f. for A003024.
 * https://oeis.org/A082403
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   E.g.f. F(x) = 1 - 1/B(x), B(x) = Sum_{n>=0} A003024(n) x^n/n!;
 *            equivalently A003024(n) = Sum_{k=1..n} C(n,k)*a(k)*A003024(n-k),
 *            so a(n) = A003024(n) - Sum_{k=1..n-1} C(n,k)*a(k)*A003024(n-k),
 *            a(0) = 0
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 10, u128 n <= 14,
 *            big any n
 * Validated: full, pass, 51 terms through n = 50 (2026-11-26)
 * Helpers:   mem, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/pow2.h"
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return 0;

    seq_t *dp = mem_new(seq_t, (size_t)(n + 1));  /* A003024 */
    seq_t *f = mem_new(seq_t, (size_t)(n + 1));   /* this sequence */
    seq_t *C = mem_new(seq_t, (size_t)(n + 1));   /* Pascal row */
    dp[0] = 1;
    f[0] = 0;
    C[0] = 1;

    for (idx_t i = 1; i <= n; i++) {
        for (idx_t k = i; k >= 1; k--)
            C[k] += C[k - 1];

        seq_t pos = 0, neg = 0;
        for (idx_t k = 1; k <= i; k++) {
            seq_t term = C[k] * pow2(k * (i - k)) * dp[i - k];
            if (k & 1) pos += term;
            else neg += term;
        }
        dp[i] = pos - neg;

        seq_t s = 0;
        for (idx_t k = 1; k < i; k++)
            s += C[k] * f[k] * dp[i - k];
        f[i] = dp[i] - s;
    }

    seq_t result = f[n];
    mem_free(dp);
    mem_free(f);
    mem_free(C);
    return result;
}
