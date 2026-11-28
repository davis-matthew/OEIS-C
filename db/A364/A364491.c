/*
 * A364491  a(n) = n / gcd(n, A163511(n)).
 * https://oeis.org/A364491
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = n / gcd(n, A163511(n)), a(0) = 0; the gcd is the product
 *            over primes p(i) of p(i)^min(v_p(n), exponent of p(i) in
 *            A163511(n))
 * Range:     u8 n <= 256, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    uint32_t pr[70];
    int np = 0;
    for (uint32_t c = 2; np < 66; c++) {
        int ok = 1;
        for (int j = 0; j < np && pr[j] * pr[j] <= c; j++) {
            if (c % pr[j] == 0) { ok = 0; break; }
        }
        if (ok) pr[np++] = c;
    }

    int r = 0;
    for (idx_t t = n; t; t >>= 1) if (t & 1) r++;

    idx_t g = 1;
    idx_t prev = 0, bitpos = 1, t = n;
    int i = 0;
    while (t) {
        if (t & 1) {
            idx_t e = bitpos - prev - 1;
            if (i + 1 == r) e += 1;
            prev = bitpos;
            idx_t p = (idx_t)pr[i];
            idx_t v = 0;
            idx_t m = n;
            while (v < e && m % p == 0) { m /= p; v++; }
            for (idx_t k = 0; k < v; k++) g *= p;
            i++;
        }
        bitpos++;
        t >>= 1;
    }
    return (seq_t)(n / g);
}
