/*
 * A011375  Number of decimal digits in the n-th term of A006960.
 * https://oeis.org/A011375
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A055642(A006960(n)), where A006960(0) = 196 and
 *            A006960(k+1) = A006960(k) + reverse_digits(A006960(k)); computed
 *            on a decimal digit array so it is exact for any n
 * Range:     u8 n <= 590, u16 n <= 8336, u32 n <= 8258, u64 n <= 8356,
 *            u128 n <= 8346, big n <= 8381
 * Validated: full, timeout, 8382 terms through n = 8381 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

seq_t a(idx_t n) {
    size_t cap = (size_t)n + 8;
    uint8_t *d = (uint8_t *)malloc(cap);   /* little-endian decimal digits */
    uint8_t *t = (uint8_t *)malloc(cap);
    size_t len = 3;
    d[0] = 6; d[1] = 9; d[2] = 1;
    for (idx_t step = 0; step < n; step++) {
        unsigned carry = 0;
        for (size_t i = 0; i < len; i++) {
            unsigned s = (unsigned)d[i] + (unsigned)d[len - 1 - i] + carry;
            if (s >= 10) { t[i] = (uint8_t)(s - 10); carry = 1; }
            else { t[i] = (uint8_t)s; carry = 0; }
        }
        if (carry) { t[len] = 1; len++; }
        uint8_t *tmp = d; d = t; t = tmp;
    }
    free(d);
    free(t);
    return (seq_t)len;
}
