/*
 * A182205  Iterate the map in A006368 starting at 40.
 * https://oeis.org/A182205
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 40; a(i+1) = f(a(i)), f the A006368 map: 3x/2 if x even, (3x+1)/4 if x == 1, (3x-1)/4 if x == 3 (mod 4)
 * Range:     u8 n <= 9, u16 n <= 71, u32 n <= 339, u64 n <= 720,
 *            u128 n <= 1683, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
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
    uint32_t r = bn_mod_u32(x, 4);
    if (r % 2 == 0) { bn_mul_u32(x, 3); bn_divmod_u32(x, 2); }
    else { bn_mul_u32(x, 3); if (r == 1) bn_add_u64(x, 1); else bn_sub_u64(x, 1); bn_divmod_u32(x, 4); }
}

seq_t a(idx_t n)
{
    static bn x = {0};
    static uint64_t at = 0;
    static int started = 0;
    uint64_t N = (uint64_t)n;
    if (!started || N < at) { bn_set_u64(&x, 40); at = 0; started = 1; }
    while (at < N) { step(&x); at++; }
    return bn_to_seq(&x);
}
