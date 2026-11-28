/*
 * A191822  Number of solutions to the Diophantine equation x1*x2 + x2*x3 +
 *          x3*x4 + x4*x5 = n, with all xi >= 1.
 * https://oeis.org/A191822
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sigma_2(n) - n*sigma_0(n) - A055507(n-1), where
 *            A055507(m) = Sum_{k=1..m} d(k)*d(m+1-k)
 * Range:     u8 n <= 21, u16 n <= 233, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;

    /* sigma_2(n) and d(n) by trial division up to sqrt(n) */
    seq_t s2 = 0;
    seq_t cnt = 0;
    for (uint64_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            uint64_t j = n / i;
            s2 += (seq_t)i * (seq_t)i;
            cnt += 1;
            if (j != i) {
                s2 += (seq_t)j * (seq_t)j;
                cnt += 1;
            }
        }
    }
    seq_t res = s2 - (seq_t)n * cnt;

    /* A055507(n-1) = Sum_{k=1..n-1} d(k)*d(n-k) */
    if (n >= 2) {
        idx_t m = n - 1;
        uint32_t *d = (uint32_t *)malloc((size_t)(m + 1) * sizeof(uint32_t));
        if (!d)
            abort();
        for (idx_t i = 0; i <= m; ++i)
            d[i] = 0;
        for (idx_t i = 1; i <= m; ++i)
            for (idx_t j = i; j <= m; j += i)
                d[j] += 1;
        seq_t conv = 0;
        for (idx_t k = 1; k <= m; ++k)
            conv += (seq_t)d[k] * (seq_t)d[n - k];
        free(d);
        res -= conv;
    }
    return res;
}
