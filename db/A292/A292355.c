/*
 * A292355  Number of distinct convex equilateral n-gons having rotational
 *          symmetry and with corner angles of m*Pi/n (0 < m <= n).
 * https://oeis.org/A292355
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = -(1+(-1)^n)/2 + (1/n) Sum_{d|n} (phi(n/d) - mu(n/d)) C(3d-1, d-1) (exact)
 * Range:     u8 n <= 11, u16 n <= 17, u32 n <= 29, u64 n <= 53, u128 n <= 101,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t phi(uint64_t m) { uint64_t r = m; for (uint64_t p = 2; p * p <= m; p++) if (m % p == 0) { while (m % p == 0) m /= p; r -= r / p; } if (m > 1) r -= r / m; return r; }
static int mob(uint64_t m) { int r = 1; for (uint64_t p = 2; p * p <= m; p++) if (m % p == 0) { m /= p; if (m % p == 0) return 0; r = -r; } return m > 1 ? -r : r; }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn s = {0}, c = {0};
    bn_set_u64(&s, 0);
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        int64_t w = (int64_t)phi(N / d) - mob(N / d);         /* >= 0 */
        bn_set_u64(&c, 1);
        for (uint64_t i = 1; i <= d - 1; i++) { bn_mul_u64(&c, 2 * d + i); bn_divmod_u32(&c, (uint32_t)i); }   /* C(3d-1, d-1) */
        bn_mul_u64(&c, (uint64_t)w);
        bn_add(&s, &s, &c);
    }
    bn_divmod_u32(&s, (uint32_t)N);
    if (N % 2 == 0) bn_sub_u64(&s, 1);
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&c);
    return v;
}
