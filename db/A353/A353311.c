/*
 * A353311  Number of distinct terms encountered when A353313 is iterated, or
 *          -1 if the iteration never reaches a finite cycle.
 * https://oeis.org/A353311
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   number of distinct terms of the orbit of n under A353313 (pre-period + cycle length)
 * Range:     u8 n <= 306, u16 n <= 19683, u32 n <= 19683, u64 n <= 19683,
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
    tort = x0; hare = x0;
    for (uint64_t i = 0; i < lam; i++) hare = f(hare);
    uint64_t mu = 0;
    while (tort != hare) { tort = f(tort); hare = f(hare); mu++; }
    return (seq_t)(mu + lam);
}
