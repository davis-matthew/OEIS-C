/*
 * A350661  a(1) = 1; a(n) = a(A007947(n) - 1) + n.
 * https://oeis.org/A350661
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n) = a(A007947(n) - 1) + n
 * Range:     u8 n <= 58, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A007947_rad(uint64_t m) {
    uint64_t result = 1;
    if (m % 2 == 0) {
        result *= 2;
        while (m % 2 == 0) m /= 2;
    }
    for (uint64_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            result *= p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) result *= m;
    return result;
}

seq_t a(idx_t n) {
    seq_t total = 0;
    uint64_t m = (uint64_t)n;
    while (m > 1) {
        total += (seq_t)m;
        m = A007947_rad(m) - 1;
    }
    total += 1; /* a(1) = 1 */
    return total;
}
