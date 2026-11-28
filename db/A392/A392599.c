/*
 * A392599  a(n) = A276087(n) mod 360, where A276087 is the primorial base
 *          exp-function applied twice.
 * https://oeis.org/A392599
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A276086(A276086(n)) mod 360; the inner value is a bignum whose primorial-base
 *            digits give the exponents of the outer product, which is reduced mod 360
 * Range:     u8 n <= 9, u16 n <= 30030, u32 n <= 30030, u64 n <= 30030,
 *            u128 n <= 30030, big any n
 * Validated: full, pass, 30031 terms through n = 30030 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"

static uint32_t A392599_np(uint32_t p)
{
    for (uint32_t c = p + 1;; c++) { int ok = 1; for (uint32_t d = 2; d * d <= c; d++) if (c % d == 0) { ok = 0; break; } if (ok) return c; }
}

seq_t a(idx_t n)
{
    bn m = {0};
    bn_set_u64(&m, 1);
    uint64_t r = (uint64_t)n;
    for (uint32_t p = 2; r; p = A392599_np(p)) {
        uint64_t d = r % p;
        r /= p;
        for (uint64_t j = 0; j < d; j++) bn_mul_u32(&m, p);
    }
    uint32_t res = 1;
    for (uint32_t p = 2; !bn_is_zero(&m); p = A392599_np(p)) {
        uint32_t d = bn_divmod_u32(&m, p);
        for (uint32_t j = 0; j < d; j++) res = res * (p % 360) % 360;
    }
    bn_free(&m);
    return (seq_t)res;
}
