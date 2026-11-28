/*
 * A164877  First bisection of A164869.
 * https://oeis.org/A164877
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002445(n) * 2n, where A002445(n) = product of primes p
 *            with (p-1) | 2n (von Staudt-Clausen)
 * Range:     u8 n <= 4, u16 n <= 14, u32 n <= 35, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A164877_isp(uint64_t p) {
    if (p < 2) return false;
    if (p < 4) return true;
    if (p % 2 == 0 || p % 3 == 0) return false;
    for (uint64_t i = 5; i * i <= p; i += 6) {
        if (p % i == 0 || p % (i + 2) == 0) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    uint64_t m = 2 * (uint64_t)n;
    seq_t r = (seq_t)m;
    for (uint64_t d = 1; d * d <= m; d++) {
        if (m % d == 0) {
            uint64_t e = m / d;
            if (A164877_isp(d + 1)) r *= (seq_t)(d + 1);
            if (e != d && A164877_isp(e + 1)) r *= (seq_t)(e + 1);
        }
    }
    return r;
}
