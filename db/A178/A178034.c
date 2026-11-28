/*
 * A178034  a(n) = binomial(n*Omega(n),Omega(n)) / n.
 * https://oeis.org/A178034
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = C(n Omega(n), Omega(n))/n = C(n Omega(n) - 1, Omega(n) - 1); a(1) = 1 (exact)
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 63, u64 n <= 255,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, w = 0;
    for (uint64_t p = 2; p * p <= m; p++) while (m % p == 0) { m /= p; w++; }
    if (m > 1) w++;
    if (w == 0) return 1;                          /* n = 1: C(0,0)/1 */
    uint64_t top = (uint64_t)n * w - 1, k = w - 1;
    bn x = {0};
    bn_set_u64(&x, 1);
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(&x, top - k + i); bn_divmod_u32(&x, (uint32_t)i); }
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
