/*
 * A275718  Numbers n for which A003961(n) < A003961(n-1).
 * https://oeis.org/A275718
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 2 with A003961(m) < A003961(m-1); found by
 *            scanning m upward with a cached position
 * Range:     u8 n <= 121, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint64_t A003961_shift(uint64_t m) {
    uint64_t result = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= q;
            }
        }
    }
    if (m > 1) result *= next_prime(m);
    return result;
}

seq_t a(idx_t n) {
    static uint64_t cnt = 0, cur = 1, prevv = 1;
    if (n < cnt || cnt == 0) {
        cnt = 0; cur = 1; prevv = 1;
    }
    while (cnt < (uint64_t)n) {
        cur++;
        uint64_t v = A003961_shift(cur);
        if (v < prevv) cnt++;
        prevv = v;
    }
    return (seq_t)cur;
}
