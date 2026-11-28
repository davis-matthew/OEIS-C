/*
 * A037106  Trajectory of 3 under map n->17n+1 if n odd, n->n/2 if n even.
 * https://oeis.org/A037106
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(0) = 3; a(i+1) = f(a(i)), f the x -> 17x+1 if x odd, x/2 if even
 * Range:     u8 n <= 5, u16 n <= 20, u32 n <= 48, u64 n <= 73, u128 n <= 171,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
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
    if (bn_is_odd(x)) { bn_mul_u32(x, 17); bn_add_u64(x, 1); }
    else bn_divmod_u32(x, 2);
}

seq_t a(idx_t n)
{
    static bn x = {0};
    static uint64_t at = 0;
    static int started = 0;
    uint64_t N = (uint64_t)n;
    if (!started || N < at) { bn_set_u64(&x, 3); at = 0; started = 1; }
    while (at < N) { step(&x); at++; }
    return bn_to_seq(&x);
}
