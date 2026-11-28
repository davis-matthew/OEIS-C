/*
 * A189528  a(n) = n + [n*r/s] + [n*t/s]; r=1, s=sqrt(3)-sqrt(2),
 *          t=sqrt(3)+sqrt(2).
 * https://oeis.org/A189528
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + [n/s] + [n t/s], s = sqrt3-sqrt2, t = sqrt3+sqrt2: 1/s = t =
 *            3.14..., t/s = 5+2 sqrt6 = 9.89..., so a(n) = 13n + [n frac(t)] + [n
 *            frac(5+2 sqrt6)]
 *            (each floor exact, from a convergent with denominator near 2^64)
 * Range:     u8 n <= 18, u16 n <= 4666, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

/* The old code used a fixed-precision rational for the constant(s), which
   drifts by one once n is large enough; beatty_u64 is exact for every
   64-bit n (see db/utils/beatty_u64.h). */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    return (seq_t)13 * (seq_t)n + (seq_t)beatty_u64(m, 2114164719169712379ULL, 14454406907221955387ULL, 0) + (seq_t)beatty_u64(m, 7488979632860260401ULL, 8330534515080964900ULL, 0);
}
