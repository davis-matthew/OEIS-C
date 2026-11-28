/*
 * A056040  Swinging factorial, a(n) = 2^(n-(n mod 2))*Product_{k=1..n}
 *          k^((-1)^(k+1)).
 * https://oeis.org/A056040
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   n! / floor(n/2)!^2 = Prod_{p <= n} p^(Sum_{i>=1} floor(n/p^i) mod 2)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 30, u64 n <= 62, u128 n <= 126,
 *            big any n
 * Validated: full, pass, 401 terms through n = 400 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* products only, so exact mod 2^w in fixed widths */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    seq_t r = 1;
    for (uint64_t p = 2; p <= N; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        uint64_t e = 0;
        for (uint64_t pk = p; pk <= N; pk *= p) { e += (N / pk) & 1; if (pk > N / p) break; }
        for (uint64_t i = 0; i < e; i++) r *= (seq_t)p;
    }
    return r;
}
