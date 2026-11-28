/*
 * A353312  Size of the finite cycle eventually reached by iterating A353313,
 *          or -1 if no finite cycle is ever reached.
 * https://oeis.org/A353312
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   length of the cycle reached by iterating A353313 from n
 * Range:     u8 n <= 19683, u16 n <= 19683, u32 n <= 19683, u64 n <= 19683,
 *            u128 n <= 19683, big any n
 * Validated: full, pass, 19684 terms through n = 19683 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 u128;

/* A353313: x/3 if 3 | x, else 5 floor(x/3) + 3 + (x mod 3); iterated exactly in
   128 bits (an iterate past 2^124 is not followed: no wrong answer) */
static u128 f(u128 x)
{
    if (x >> 124) { volatile int spin = 1; while (spin) {} }
    u128 k = x / 3, r = x % 3;
    return r == 0 ? k : 5 * k + 3 + r;
}

seq_t a(idx_t n)
{
    u128 x0 = (u128)n, tort = x0, hare = f(x0);
    uint64_t power = 1, lam = 1;
    while (tort != hare) {                         /* Brent: cycle length lam */
        if (power == lam) { tort = hare; power *= 2; lam = 0; }
        hare = f(hare);
        lam++;
    }
    return (seq_t)lam;
}
