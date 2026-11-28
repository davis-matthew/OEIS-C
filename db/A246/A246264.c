/*
 * A246264  Inverse function for injection A246263.
 * https://oeis.org/A246264
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of m in 1..n with A003961(m) == 3 (mod 4);
 *            computed by direct counting with trial-division factoring
 * Range:     u8 n <= 524, u16 n <= 10001, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10002 terms through n = 10001 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static bool A246264_ok(uint64_t m) {
    uint64_t r = 1; /* A003961(m) mod 4 */
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p) & 3;
            while (m % p == 0) {
                m /= p;
                r = (r * q) & 3;
            }
        }
    }
    if (m > 1) {
        r = (r * (next_prime(m) & 3)) & 3;
    }
    return r == 3;
}

seq_t a(idx_t n) {
    uint64_t count = 0;
    for (uint64_t m = 1; m <= (uint64_t)n; m++) {
        if (A246264_ok(m)) count++;
    }
    return (seq_t)count;
}
