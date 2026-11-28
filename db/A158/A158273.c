/*
 * A158273  Indices of single-digit numbers in A061049.
 * https://oeis.org/A158273
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less, fini
 * Formula:   a(n) = n-th m >= 8 such that A061049(m) < 10; found by direct
 *            search (m <= 300 suffices, since A061049(m) >= (m^2-64)/4096)
 * Range:     u8 n <= 10, u16 n <= 10, u32 n <= 10, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A158273_gcd(uint64_t x, uint64_t y)
{
    while (y) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t m;
    if (n == 0) return (seq_t)0;
    for (m = 8; m <= 400; m++) {
        uint64_t num = m * m - 64;
        uint64_t den = 64 * m * m;
        uint64_t g = A158273_gcd(num, den);
        uint64_t v = num / g;
        if (v < 10) {
            cnt++;
            if (cnt == (uint64_t)n) return (seq_t)m;
        }
    }
    return (seq_t)0;
}
