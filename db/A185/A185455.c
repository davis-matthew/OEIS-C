/*
 * A185455  Trajectory of 7 under repeated application of the map in A185452.
 * https://oeis.org/A185455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 7; a(i+1) = f(a(i)), f the A185452 map: x/2 if x even, (5x+1)/2 if x odd
 * Range:     u8 n <= 8, u16 n <= 23, u32 n <= 124, u64 n <= 496,
 *            u128 n <= 757, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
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
    if (bn_is_odd(x)) { bn_mul_u32(x, 5); bn_add_u64(x, 1); }
    bn_divmod_u32(x, 2);
}

seq_t a(idx_t n)
{
    static bn x = {0};
    static uint64_t at = 0;
    static int started = 0;
    uint64_t N = (uint64_t)n;
    if (!started || N < at) { bn_set_u64(&x, 7); at = 1; started = 1; }
    while (at < N) { step(&x); at++; }
    return bn_to_seq(&x);
}
