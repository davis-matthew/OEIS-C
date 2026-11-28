/*
 * A366610  Number of successive occurrences of the same first digits in
 *          A366585.
 * https://oeis.org/A366610
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   lengths of the runs of equal leading digits in A366585 (the previous digit-group walk,
 *            with every quantity exact)
 * Range:     u8 n <= 22, u16 n <= 40, u32 n <= 85, u64 n <= 175,
 *            u128 n <= 346, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* same walk as before: p = 10^(digits-1), o = offset inside the block d*p;
   count = (p - o + d - 1)/d, o <- o + count*d - p; all multi-limb */
seq_t a(idx_t n)
{
    bn p = {0}, o = {0}, c = {0}, t = {0};
    bn_set_u64(&p, 1); bn_set_u64(&o, 0);
    uint32_t d = 1;
    for (uint64_t i = 1;; i++) {
        while (bn_cmp(&o, &p) >= 0) {
            bn_sub(&o, &o, &p);
            if (++d == 10) { bn_mul_u32(&p, 10); d = 1; }
        }
        bn_sub(&c, &p, &o); bn_add_u64(&c, d - 1); bn_divmod_u32(&c, d);
        if (i == (uint64_t)n) break;
        bn_copy(&t, &c); bn_mul_u32(&t, d); bn_add(&o, &o, &t); bn_sub(&o, &o, &p);
        if (++d == 10) { bn_mul_u32(&p, 10); d = 1; }
    }
    seq_t v = bn_to_seq(&c);
    bn_free(&p); bn_free(&o); bn_free(&c); bn_free(&t);
    return v;
}
