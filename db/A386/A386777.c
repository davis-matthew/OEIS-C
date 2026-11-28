/*
 * A386777  a(n) = n^2*sigma_6(n).
 * https://oeis.org/A386777
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, mult, easy
 * Formula:   a(n) = n^2 * sigma_6(n), sigma_6 multiplicative with sigma_6(p^e) = Sum_{j=0..e} p^(6j)
 *            (products and sums only: exact mod 2^w)
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 15, u64 n <= 255,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t m = (uint64_t)n;
    seq_t s = 1;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        seq_t q = (seq_t)p * (seq_t)p * (seq_t)p, t = 1, f = 1;
        q = q * q;
        for (unsigned j = 1; j <= e; j++) { t *= q; f += t; }
        s *= f;
    }
    seq_t N = (seq_t)n, r = s;
    for (int i = 0; i < 2; i++) r *= N;
    return r;
}
