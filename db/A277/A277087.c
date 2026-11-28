/*
 * A277087  a(0) = 1, a(n) = (denominator of the Bernoulli number B_{2n})/3,
 *          for n>=1.
 * https://oeis.org/A277087
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(0) = 1; a(n) = den(B_2n)/3 = Prod {p prime, p != 3, (p-1) | 2n} p (von Staudt-Clausen)
 * Range:     u8 n <= 5, u16 n <= 17, u32 n <= 89, u64 n <= 269,
 *            u128 n <= 1889, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* products only (exact mod 2^w in fixed widths) */
seq_t a(idx_t n)
{
    uint64_t m = 2 * (uint64_t)n;
    if (n == 0) return 1;
    seq_t r = 1;
    for (uint64_t d = 1; d * d <= m; d++) {
        if (m % d) continue;
        uint64_t ds[2] = {d, m / d};
        for (int t = 0; t < (d * d == m ? 1 : 2); t++) {
            uint64_t p = ds[t] + 1;
            if (p == 3) continue;
            int pr = 1;
            for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr) r *= (seq_t)p;
        }
    }
    return r;
}
