/*
 * A321552  a(n) = Sum_{d|n} (-1)^(n/d+1)*d^7.
 * https://oeis.org/A321552
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = Sum_{d|n} (-1)^(n/d+1) d^7, multiplicative: a(2^e) = (63 2^(7e+1) + 1)/127,
 *            a(p^e) = 1 + p^7 + ... + p^(7e) for odd p
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 23, u64 n <= 565,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* the division by 127 is exact: in fixed widths a multiplication by
   127^-1 mod 2^128 (products and sums only otherwise) */
static seq_t div127(seq_t x)
{
#ifdef __cplusplus
    return x / (seq_t)127;
#else
    unsigned __int128 inv = 1, d = 127;
    for (int i = 0; i < 7; i++) inv *= 2 - d * inv;
    return (seq_t)((unsigned __int128)x * inv);
#endif
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, e2 = 0;
    seq_t r = 1;
    while (m % 2 == 0) { m /= 2; e2++; }
    if (e2) {
        seq_t p = 1;
        for (uint64_t i = 0; i < 7 * e2 + 1; i++) p *= (seq_t)2;
        r *= div127((seq_t)63 * p + (seq_t)1);
    }
    for (uint64_t p = 3; m > 1; p += 2) {
        if (p * p > m) p = m;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        seq_t p7 = 1, s = 1, pw = 1;
        for (int i = 0; i < 7; i++) p7 *= (seq_t)p;
        for (uint64_t k = 1; k <= e; k++) { pw *= p7; s += pw; }
        r *= s;
    }
    return r;
}
