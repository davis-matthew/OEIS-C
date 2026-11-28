/*
 * A057031  Sequence of differences of A057030.
 * https://oeis.org/A057031
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A057030(n+1) - A057030(n), where A057030(n) =
 *            A007062(n+1) - 1
 * Range:     u8 n <= 156, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A007062_a(idx_t n) {
    uint64_t p = (uint64_t)n;
    if (n <= 2) return (seq_t)p;
    for (uint64_t m = (uint64_t)n - 1; m >= 2; m--) {
        if (p > m) {
            uint64_t q = p - m - 1;
            uint64_t k = q / m;
            uint64_t r = q % m;
            p = m + 1 + k * m + (m - 1 - r);
        }
    }
    return (seq_t)p;
}

static seq_t A057030_a(idx_t n) {
    return A007062_a(n + 1) - 1;
}

seq_t a(idx_t n) {
    return A057030_a(n + 1) - A057030_a(n);
}
