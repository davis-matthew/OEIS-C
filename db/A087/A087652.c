/*
 * A087652  Product of the nonprime divisors of n.
 * https://oeis.org/A087652
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = product of the nonprime divisors of n (products only)
 * Range:     u8 n <= 11, u16 n <= 35, u32 n <= 71, u64 n <= 239,
 *            u128 n <= 719, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    seq_t r = 1;
    for (uint64_t d = 1; d * d <= N; d++) {
        if (N % d) continue;
        uint64_t e[2] = {d, N / d};
        for (int t = 0; t < (d * d == N ? 1 : 2); t++) {
            uint64_t x = e[t];
            int pr = x >= 2;
            for (uint64_t q = 2; q * q <= x && pr; q++) if (x % q == 0) pr = 0;
            if (!pr) r *= (seq_t)x;
        }
    }
    return r;
}
