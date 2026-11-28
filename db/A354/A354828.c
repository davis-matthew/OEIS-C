/*
 * A354828  Denominators of Dirichlet inverse of fraction A003961(n) /
 *          sigma(n).
 * https://oeis.org/A354828
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   denominator of the Dirichlet inverse of A003961(n)/sigma(n) (exact rationals)
 * Range:     u8 n <= 15, u16 n <= 63, u32 n <= 255, u64 n <= 2047,
 *            u128 n <= 65535, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

static int isp(uint64_t p) { if (p < 2) return 0; for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) return 0; return 1; }

/* Dirichlet inverse g of f(n) = A003961(n)/sigma(n): f and g are multiplicative,
   g(p^e) = -Sum_{i=1..e} f(p^i) g(p^(e-i)), f(p^i) = q^i/sigma(p^i), q the next prime (exact) */
static void ginv(br *out, uint64_t n)
{
    br_set_i64(out, 1, 1);
    uint64_t m = n;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        uint64_t q = p + 1;
        while (!isp(q)) q++;
        br *g = (br *)calloc(e + 1, sizeof(br));
        br f = {{0}, {0}, 0}, t = {{0}, {0}, 0};
        br_set_i64(&g[0], 1, 1);
        for (uint64_t k = 1; k <= e; k++) {
            br_set_i64(&g[k], 0, 1);
            for (uint64_t i = 1; i <= k; i++) {
                br_set_i64(&f, 1, 1);
                bn_pow_u64(&f.num, q, i);
                bn_pow_u64(&f.den, p, i + 1); bn_sub_u64(&f.den, 1); bn_divmod_u32(&f.den, (uint32_t)(p - 1));
                br_norm(&f);
                br_mul(&t, &f, &g[k - i]);
                br_sub(&g[k], &g[k], &t);
            }
        }
        br_mul(out, out, &g[e]);
        for (uint64_t k = 0; k <= e; k++) br_free(&g[k]);
        free(g); br_free(&f); br_free(&t);
    }
}

seq_t a(idx_t n)
{
    br g = {{0}, {0}, 0};
    ginv(&g, (uint64_t)n);
    seq_t v = br_den_seq(&g);
    br_free(&g);
    return v;
}
