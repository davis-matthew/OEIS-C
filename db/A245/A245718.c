/*
 * A245718  Integer part of sum of fractions A182972(k) / A182973(k) such that
 *          A182972(k) + A182973(k) = n.
 * https://oeis.org/A245718
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor( Sum_{1<=a<n/2, gcd(a,n)=1} a/(n-a) ), computed
 *            with 128-bit fixed-point fractions (each term rounded up)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A245718_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n) {
    if (n < 3) return (seq_t)0;
    uint64_t N = (uint64_t)n;
    unsigned __int128 s = 0;
    uint64_t whole = 0;
    for (uint64_t k = 1; k * 2 < N; ++k) {
        if (A245718_gcd(k, N) != 1) continue;
        uint64_t b = N - k;
        unsigned __int128 r = k, frac = 0;
        for (int i = 0; i < 128; ++i) {
            r <<= 1;
            frac <<= 1;
            if (r >= b) { r -= b; frac |= 1; }
        }
        if (r != 0) frac += 1; /* round up so the sum is never below the true value */
        s += frac;
        if (s < frac) ++whole;
    }
    return (seq_t)whole;
}
