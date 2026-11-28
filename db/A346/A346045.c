/*
 * A346045  Decimal expansion of Sum_{k>=0} 1/(k! * A003266(k)).
 * https://oeis.org/A346045
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = floor(10^(n-1) * c) mod 10, where c = Sum_{k>=0} 1/(k! *
 *            A003266(k)), A003266(k) = Product_{i=1..k} F(i); computed with a
 *            fixed-point base-10^9 bignum series, exact to about 1000 digits
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned __int128 A346045_u128;

static void A346045_div(uint32_t *t, size_t L, uint64_t d) {
    A346045_u128 rem = 0;
    for (size_t i = 0; i < L; i++) {
        A346045_u128 cur = rem * 1000000000u + t[i];
        t[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

seq_t a(idx_t n) {
    size_t nn = (size_t)n;
    size_t L = (nn + 40) / 9 + 3;   /* limb 0 = integer part, then fractional limbs */
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *s = (uint32_t *)calloc(L, sizeof(uint32_t));
    t[0] = 1;
    s[0] = 1;
    uint64_t fa = 0, fb = 1; /* F(0), F(1) */
    for (uint64_t k = 1; k <= 93; k++) {
        uint64_t f = fb;
        uint64_t nx = fa + fb;
        fa = fb;
        fb = nx;
        A346045_div(t, L, k);
        if (f > 1) A346045_div(t, L, f);
        int nz = 0;
        for (size_t i = 0; i < L; i++) if (t[i]) { nz = 1; break; }
        if (!nz) break;
        uint32_t carry = 0;
        for (size_t i = L; i-- > 0;) {
            uint32_t v = s[i] + t[i] + carry;
            if (v >= 1000000000u) { v -= 1000000000u; carry = 1; } else carry = 0;
            s[i] = v;
        }
    }
    int digit;
    if (nn == 1) {
        digit = (int)(s[0] % 10);
    } else {
        size_t j = nn - 1; /* 1-based fractional digit index */
        size_t limb = 1 + (j - 1) / 9;
        size_t pos = (j - 1) % 9;
        uint32_t v = s[limb];
        for (size_t i = 0; i < 8 - pos; i++) v /= 10;
        digit = (int)(v % 10);
    }
    free(t);
    free(s);
    return (seq_t)digit;
}
