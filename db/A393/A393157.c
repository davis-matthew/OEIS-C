/*
 * A393157  Smallest positive number m such that A000538(m) is divisible by n.
 * https://oeis.org/A393157
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = smallest m >= 1 with n | A000538(m); found by search,
 *            accumulating sum of k^4 mod n
 * Range:     u8 n <= 99, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t s = 0;
    uint64_t m = 0;
    for (;;) {
        m++;
        uint64_t r = m % N;
        uint64_t r2 = (uint64_t)(((unsigned __int128)r * r) % N);
        uint64_t r4 = (uint64_t)(((unsigned __int128)r2 * r2) % N);
        s = (s + r4) % N;
        if (s == 0) break;
    }
    return (seq_t)m;
}
