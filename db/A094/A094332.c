/*
 * A094332  Iterate the map in A006368 starting at 12.
 * https://oeis.org/A094332
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 12; a(i+1) = f(a(i)), f the A006369 map: 2x/3 if 3 | x, (4x-1)/3 if x == 1, (4x+1)/3 if x == 2 (mod 3)
 *            (the terms 12, 8, 11, 15, 10, 13, ... follow A006369, the inverse of A006368)
 * Range:     u8 n <= 23, u16 n <= 71, u32 n <= 358, u64 n <= 683,
 *            u128 n <= 1001, big any n
 * Validated: full, pass, 1001 terms through n = 1001 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* The trajectory is followed exactly in multi-limb arithmetic (terms can
   exceed 128 bits and come back down) and each term is folded into seq_t
   (exact in the big build, mod 2^w where it does not fit). */
static void step(bn *x)
{
    uint32_t r = bn_mod_u32(x, 3);
    if (r == 0) { bn_mul_u32(x, 2); bn_divmod_u32(x, 3); }
    else { bn_mul_u32(x, 4); if (r == 1) bn_sub_u64(x, 1); else bn_add_u64(x, 1); bn_divmod_u32(x, 3); }
}

seq_t a(idx_t n)
{
    static bn x = {0};
    static uint64_t at = 0;
    static int started = 0;
    uint64_t N = (uint64_t)n;
    if (!started || N < at) { bn_set_u64(&x, 12); at = 1; started = 1; }
    while (at < N) { step(&x); at++; }
    return bn_to_seq(&x);
}
