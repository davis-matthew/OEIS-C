/*
 * A306147  Expansion of e.g.f. Product_{k>=1} (1 + (exp(x)-1)^(k^2)) / (1 -
 *          (exp(x)-1)^(k^2)).
 * https://oeis.org/A306147
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} Stirling2(n,k) * A103265(k) * k!, where
 *            A103265 = coefficients of Product_{k>=1} (1+x^(k^2))/(1-x^(k^2))
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 29,
 *            big any n
 * Validated: full, pass, 421 terms through n = 420 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t len = n + 1;
    seq_t *c = mem_new(seq_t, (size_t)len);
    seq_t *s = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) { c[i] = 0; s[i] = 0; }
    c[0] = 1;
    for (idx_t m = 1; m * m <= n; m++) {
        idx_t sq = m * m;
        /* multiply by 1/(1-x^sq) */
        for (idx_t i = sq; i < len; i++) c[i] += c[i - sq];
        /* multiply by (1+x^sq) */
        for (idx_t i = n; i >= sq; i--) c[i] += c[i - sq];
    }
    /* Stirling numbers of the second kind, row n */
    s[0] = 1;
    for (idx_t i = 1; i <= n; i++) {
        for (idx_t j = i; j >= 1; j--) {
            s[j] = (seq_t)j * s[j] + s[j - 1];
        }
        s[0] = 0;
    }
    seq_t result = 0;
    seq_t fact = 1;
    for (idx_t k = 0; k <= n; k++) {
        if (k > 0) fact *= (seq_t)k;
        result += s[k] * c[k] * fact;
    }
    mem_free(c);
    mem_free(s);
    return result;
}
