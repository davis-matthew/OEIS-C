/*
 * A396931  Decimal expansion of the sum of the reciprocals of A279662.
 * https://oeis.org/A396931
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  cons, nonn
 * Formula:   sum_{k>=0} 1/A279662(k), A279662(k)=Product_{j=1..k}
 *            j*(j+1)*(4j-1)/6; digit n of the constant (fixed-point base 10^4
 *            arithmetic)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

uint64_t dummy_unused_A396931_marker;

seq_t a(idx_t n)
{
    const uint64_t B = 10000;
    size_t frac = (size_t)((n - 1 + 16) / 4 + 2);
    size_t L = frac + 1;
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *s = (uint32_t *)calloc(L, sizeof(uint32_t));
    t[0] = 1;
    s[0] = 1;
    size_t start = 0;
    for (uint64_t k = 1; ; ++k) {
        uint64_t d = k * (k + 1) * (4 * k - 1) / 6;
        uint64_t rem = 0;
        while (start < L && t[start] == 0 && rem == 0) start++;
        if (start >= L) break;
        for (size_t i = start; i < L; ++i) {
            uint64_t cur = rem * B + t[i];
            t[i] = (uint32_t)(cur / d);
            rem = cur % d;
        }
        uint32_t carry = 0;
        for (size_t i = L; i-- > start; ) {
            uint32_t v = s[i] + t[i] + carry;
            if (v >= B) { v -= (uint32_t)B; carry = 1; } else carry = 0;
            s[i] = v;
        }
        for (size_t i = start; carry && i-- > 0; ) {
            uint32_t v = s[i] + carry;
            if (v >= B) { v -= (uint32_t)B; carry = 1; } else carry = 0;
            s[i] = v;
        }
    }
    unsigned digit;
    if (n == 1) {
        digit = s[0] % 10;
    } else {
        uint64_t m = n - 1;               /* fractional position, 1-based */
        size_t limb = 1 + (size_t)((m - 1) / 4);
        unsigned pos = (unsigned)((m - 1) % 4);
        uint32_t v = s[limb];
        unsigned div = 1000;
        for (unsigned i = 0; i < pos; ++i) div /= 10;
        digit = (v / div) % 10;
    }
    free(t);
    free(s);
    return (seq_t)digit;
}
