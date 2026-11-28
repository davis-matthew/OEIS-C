/*
 * A319362  a(n) = [x^n] exp(Sum_{k>=1} sigma(n*k)*x^k/k).
 * https://oeis.org/A319362
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   b(0) = 1, m b(m) = Sum_{k=1..m} sigma(n k) b(m-k) (exp of the series); a(n) = b(n) (exact)
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 11, u64 n <= 23, u128 n <= 47,
 *            big any n
 * Validated: full, pass, 960 terms through n = 959 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t sigma(uint64_t m) { uint64_t s = 0; for (uint64_t d = 1; d * d <= m; d++) if (m % d == 0) { s += d; if (d * d != m) s += m / d; } return s; }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn *b = (bn *)calloc(N + 1, sizeof(bn));
    uint64_t *sg = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    bn t = {0};
    for (uint64_t k = 1; k <= N; k++) sg[k] = sigma(N * k);
    bn_set_u64(&b[0], 1);
    for (uint64_t m = 1; m <= N; m++) {
        bn_set_u64(&b[m], 0);
        for (uint64_t k = 1; k <= m; k++) {
            bn_copy(&t, &b[m - k]);
            if (sg[k] >> 32) bn_mul_u64(&t, sg[k]); else bn_mul_u32(&t, (uint32_t)sg[k]);
            bn_add(&b[m], &b[m], &t);
        }
        bn_divmod_u32(&b[m], (uint32_t)m);            /* exact: the coefficients are integers */
    }
    seq_t v = bn_to_seq(&b[N]);
    for (uint64_t m = 0; m <= N; m++) bn_free(&b[m]);
    free(b); free(sg); bn_free(&t);
    return v;
}
