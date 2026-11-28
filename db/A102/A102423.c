/*
 * A102423  Start at x=2n+1, iterate the map x -> A337349(x); sequence gives
 *          smallest number in the resulting cycle, or -1 if the trajectory
 *          never cycles.
 * https://oeis.org/A102423
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest element of the cycle reached by iterating x ->
 *            A337349(x) from 2n+1, or -1 if none is found; found by Brent
 *            cycle detection with an iteration cap
 * Range:     u8 n <= 6, u16 n <= 264, u32 n <= 9999, u64 n <= 9999,
 *            u128 n <= 9999, big any n
 * Validated: full, pass, 10000 terms through n = 9999 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A102423_step(seq_t x)
{
    x = 3 * x + 1;
    while ((x & 1) == 0) x >>= 1;
    x = 3 * x - 1;
    while ((x & 1) == 0) x >>= 1;
    return x;
}

seq_t a(idx_t n)
{
    seq_t x0 = (seq_t)n * 2 + 1;
    seq_t tort = x0;
    seq_t hare = A102423_step(x0);
    unsigned long long power = 1, lam = 1, steps = 0;
    const unsigned long long CAP = 2000000ULL;

    while (tort != hare) {
        if (power == lam) {
            tort = hare;
            power *= 2;
            lam = 0;
        }
        hare = A102423_step(hare);
        lam++;
        if (++steps > CAP) return (seq_t)0 - 1;
    }
    /* tort is in the cycle; walk it for the minimum */
    seq_t mn = tort;
    seq_t y = A102423_step(tort);
    unsigned long long guard = 0;
    while (y != tort) {
        if (y < mn) mn = y;
        y = A102423_step(y);
        if (++guard > CAP) return (seq_t)0 - 1;
    }
    return mn;
}
