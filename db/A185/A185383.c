/*
 * A185383  a(n) is the denominator of the fraction
 *          |n^2/A049417(n)-A064380(n)|.
 * https://oeis.org/A185383
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, frac, look
 * Formula:   a(n) = s/gcd(n^2, s) where s = A049417(n) (isigma); this equals
 *            the denominator of |n^2/s - A064380(n)|, since A064380(n)*s is a
 *            multiple of s
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

static seq_t A185383_isigma(uint64_t m)
{
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(m, pr, ex, &cnt);
    seq_t result = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t e = ex[i];
        seq_t pw = (seq_t)pr[i];   /* p^(2^k) */
        seq_t term = 1;
        while (e) {
            if (e & 1ULL) term *= (pw + (seq_t)1);
            e >>= 1;
            if (e) pw = pw * pw;
        }
        result *= term;
    }
    return result;
}

static seq_t A185383_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n < 2) return 1;
    seq_t s = A185383_isigma((uint64_t)n);
    seq_t n2 = (seq_t)n * (seq_t)n;
    seq_t g = A185383_gcd(s, n2);
    return s / g;
}
