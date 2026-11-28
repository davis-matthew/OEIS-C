/*
 * A263450  Smallest integer k>0 such that there is at least one zero in the
 *          decimal representation of prime(n)^k.
 * https://oeis.org/A263450
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   least k > 0 such that prime(n)^k has a digit 0 (exact powers)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t p = 1, c = 0;
    while (c < (uint64_t)n) {
        p++;
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        c += pr;
    }
    bn x = {0};
    bn_set_u64(&x, 1);
    for (uint64_t k = 1;; k++) {
        bn_mul_u64(&x, p);
        unsigned char *d;
        int len = bn_decimal(&x, &d), z = 0;
        for (int i = 0; i < len; i++) if (!d[i]) z = 1;
        free(d);
        if (z) { bn_free(&x); return (seq_t)k; }
    }
}
