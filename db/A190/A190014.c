/*
 * A190014  a(0)=0, a(1)=1, if n = (n-1)', then a(n)=0 otherwise
 *          a(n)=2*a((n-1)'), where n' is the arithmetic derivative of n.
 * https://oeis.org/A190014
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   follow x -> (x-1)' from x = n: a(n) = 2^s if 1 is reached after s
 *            steps, 0 if 0, a fixed point x = (x-1)' or a cycle is reached
 *            (a = 2^s a forces 0 on a cycle)
 * Range:     u8 n <= 54, u16 n <= 2336, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 4991 terms through n = 5000 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code recursed on a((n-1)') and never stopped on the cycle
   211 -> 247 -> 211 (210' = 247, 246' = 211), overflowing the stack. */
static uint64_t A190014_deriv(uint64_t m)
{
    uint64_t r = 0, t = m, p;
    if (m <= 1) return 0;
    for (p = 2; p * p <= t; p++)
        while (t % p == 0) { t /= p; r += m / p; }
    if (t > 1) r += m / t;
    return r;
}

seq_t a(idx_t n)
{
    enum { MAXS = 4096 };
    uint64_t seen[MAXS], x = (uint64_t)n;
    unsigned s = 0, i;
    for (;;) {
        uint64_t y;
        if (x == 0) return (seq_t)0;
        if (x == 1) {
            seq_t r = 1;
            for (i = 0; i < s; i++) r *= 2;
            return r;
        }
        for (i = 0; i < s && i < MAXS; i++)
            if (seen[i] == x) return (seq_t)0;          /* on a cycle */
        if (s < MAXS) seen[s] = x;
        y = A190014_deriv(x - 1);
        if (y == x) return (seq_t)0;                    /* n = (n-1)' */
        x = y;
        s++;
    }
}
