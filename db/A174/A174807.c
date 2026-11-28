/*
 * A174807  Floor(10^n/4) - A173228(n).
 * https://oeis.org/A174807
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = floor(10^n/4) - A173228(n) = floor(s5(2^n)/4), where
 *            s5(m) is the base-5 digit sum of m (Legendre/Kummer: A173228(n)
 *            = (10^n - s5(10^n))/4, and s5(10^n) = s5(2^n))
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static seq_t A174807_a(idx_t n)
{
    size_t cap = (size_t)n / 2 + 4;
    uint8_t *d = (uint8_t *)malloc(cap);
    size_t len = 1;
    unsigned long long sum = 0;
    if (!d) exit(1);
    d[0] = 1;
    for (idx_t k = 0; k < n; ++k) {
        unsigned carry = 0;
        for (size_t i = 0; i < len; ++i) {
            unsigned v = d[i] * 2u + carry;
            d[i] = (uint8_t)(v % 5);
            carry = v / 5;
        }
        if (carry) d[len++] = (uint8_t)carry;
    }
    for (size_t i = 0; i < len; ++i) sum += d[i];
    free(d);
    return (seq_t)(sum / 4);
}

seq_t a(idx_t n)
{
    return A174807_a(n);
}
