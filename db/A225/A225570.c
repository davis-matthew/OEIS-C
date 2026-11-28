/*
 * A225570  The greedy smallest infinite reverse Collatz (3x+1) sequence.
 * https://oeis.org/A225570
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   1, 2, 4, 8, then x -> (x-1)/3 if that is an integer, x is even and (x-1)/3 is not a
 *            multiple of 3, else x -> 2x (exact)
 * Range:     u8 n <= 32, u16 n <= 66, u32 n <= 116, u64 n <= 269,
 *            u128 n <= 542, big any n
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
    static bn x = {0};
    static uint64_t at = 0;
    if (n <= 4) return (seq_t)((uint64_t)1 << (n - 1));
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 8); at = 4; }
    while (at < (uint64_t)n) {
        bn t = {0};
        bn_copy(&t, &x); bn_sub_u64(&t, 1);
        int ok = !bn_is_odd(&x) && bn_mod_u32(&t, 3) == 0;
        if (ok) { bn_divmod_u32(&t, 3); if (bn_mod_u32(&t, 3) == 0) ok = 0; }
        if (ok) bn_copy(&x, &t); else bn_shl(&x, 1);
        bn_free(&t);
        at++;
    }
    return bn_to_seq(&x);
}
