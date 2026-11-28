/*
 * A163590  Odd part of the swinging factorial A056040.
 * https://oeis.org/A163590
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   odd part of the swinging factorial n!/floor(n/2)!^2
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 64, u128 n <= 128,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* swinging factorial m! / floor(m/2)!^2 = Prod_p p^(Sum_i floor(m/p^i) mod 2), skipping p = 2
   when odd != 0 (products only: exact mod 2^w) */
static seq_t swing(uint64_t m, int odd)
{
    seq_t r = 1;
    for (uint64_t p = 2 + (odd ? 1 : 0); p <= m; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        uint64_t e = 0;
        for (uint64_t pk = p; pk <= m; pk *= p) { e += (m / pk) & 1; if (pk > m / p) break; }
        for (uint64_t i = 0; i < e; i++) r *= (seq_t)p;
    }
    return r;
}

seq_t a(idx_t n)
{
    return swing((uint64_t)n, 1);
}
