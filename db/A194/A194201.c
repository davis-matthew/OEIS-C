/*
 * A194201  Partial sums of A194200.
 * https://oeis.org/A194201
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} A194200(m), where A194200(m) =
 *            floor(Sum_{k=1..m} frac(k*e)); computed with 110-bit fixed-point
 *            e-2
 * Range:     u8 n <= 32, u16 n <= 512, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    typedef unsigned __int128 u128_t;
    const int SH = 110;
    const u128_t S = ((u128_t)1) << SH;
    const u128_t MASK = S - 1;

    /* alpha = e - 2 = sum_{k>=2} 1/k!  (fixed point, scale 2^110) */
    u128_t alpha = 0;
    {
        u128_t term = S;
        for (unsigned k = 1; k < 40; ++k) {
            term /= k;
            if (k >= 2) alpha += term;
        }
    }

    u128_t f = 0;      /* frac(k*alpha) */
    u128_t sum = 0;    /* fractional remainder of running sum */
    uint64_t whole = 0; /* A194200(m) */
    uint64_t total = 0;

    for (idx_t k = 1; k <= n; ++k) {
        f += alpha;
        if (f >= S) f -= S;
        sum += f;
        whole += (uint64_t)(sum >> SH);
        sum &= MASK;
        total += whole;
    }
    return (seq_t)total;
}
