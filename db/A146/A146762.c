/*
 * A146762  Terms of A061039 that are multiple of 10, in the order in which
 *          they appear.
 * https://oeis.org/A146762
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over m >= 3 for the terms A061039(m) = (m^2-9)/gcd(m^2-9,
 *            9*m^2) that are divisible by 10; a(n) is the n-th such term
 * Range:     u8 n <= 3, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A146762_gcd64(uint64_t x, uint64_t y)
{
    while (y != 0) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static uint64_t A061039_a(uint64_t m)
{
    uint64_t sq = m * m;
    uint64_t num = sq - 9;
    uint64_t den = 9 * sq;
    uint64_t g = A146762_gcd64(num, den);
    return num / g;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 2;
    uint64_t val = 0;
    while (count < (uint64_t)n) {
        m++;
        val = A061039_a(m);
        if (val % 10 == 0) count++;
    }
    return (seq_t)val;
}
