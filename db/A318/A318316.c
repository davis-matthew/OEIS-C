/*
 * A318316  Multiplicative with a(p^e) = 2^A007306(e).
 * https://oeis.org/A318316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = 2^A318322(n) = Product_{p^e || n} 2^A007306(e), where
 *            A007306(e) = A002487(2e-1) for e>0
 * Range:     u8 n <= 1727, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A007306_stern(uint64_t m) {
    uint64_t x = 1, y = 0;
    while (m > 0) {
        if (m & 1) y += x;
        else x += y;
        m >>= 1;
    }
    return y;
}

static uint64_t A007306_a(uint64_t n) {
    if (n == 0) return 1;
    return A007306_stern(2 * n - 1);
}

seq_t a(idx_t n) {
    uint64_t total = 0;
    idx_t p;
    for (p = 2; p <= n / p; p++) {
        if (n % p == 0) {
            uint64_t e = 0;
            while (n % p == 0) {
                n /= p;
                e++;
            }
            total += A007306_a(e);
        }
    }
    if (n > 1) total += 1;
    seq_t result = 1;
    for (uint64_t i = 0; i < total; i++) {
        result *= 2;
        if (result == 0) break;
    }
    return result;
}
