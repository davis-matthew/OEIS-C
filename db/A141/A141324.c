/*
 * A141324  Sum of digits of A002452(n).
 * https://oeis.org/A141324
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007953(A002452(n)) = digit sum of (9^n - 1)/8, with
 *            A002452 built in decimal as b(n) = 9*b(n-1) + 1, b(0) = 0
 * Range:     u8 n <= 57, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    /* (9^n - 1)/8 has at most n decimal digits; store in base 10^9 limbs */
    size_t limbs = (size_t)(n / 9) + 2;
    uint32_t *d = (uint32_t *)malloc(limbs * sizeof(uint32_t));
    size_t len = 1, j;
    idx_t i;
    uint64_t s = 0;
    seq_t r;

    if (!d) return (seq_t)0;
    d[0] = 0;

    for (i = 0; i < n; i++) {
        uint64_t carry = 1; /* the "+1" */
        for (j = 0; j < len; j++) {
            uint64_t v = (uint64_t)d[j] * 9u + carry;
            d[j] = (uint32_t)(v % 1000000000u);
            carry = v / 1000000000u;
        }
        while (carry) {
            d[len++] = (uint32_t)(carry % 1000000000u);
            carry /= 1000000000u;
        }
    }

    for (j = 0; j < len; j++) {
        uint32_t x = d[j];
        while (x) {
            s += x % 10u;
            x /= 10u;
        }
    }
    free(d);

    r = (seq_t)s;
    return r;
}
