/*
 * A163480  Row 0 of A163334 (column 0 of A163336).
 * https://oeis.org/A163480
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A163332(A037314(n)); A037314(n) = base-3 digits of n read
 *            in base 9. Computed directly in ternary digits
 * Range:     u8 n <= 26, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    uint8_t d[64];
    size_t len = 0;
    idx_t t = n;
    while (t > 0) {
        d[len++] = (uint8_t)(t % 3);
        t /= 3;
    }

    seq_t result = 0;
    seq_t p9 = 1;
    for (size_t i = 0; i < len; ++i) {
        int parity = 0;
        for (size_t k = i + 1; k < len; ++k) {
            if (d[k] == 1) parity ^= 1;
        }
        result += (seq_t)d[i] * p9;
        if (parity) result += (seq_t)6 * p9;
        p9 *= 9;
    }
    return result;
}
