/*
 * A163408  Positive integers n such that A008475(n) is composite.
 * https://oeis.org/A163408
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th integer m >= 2 such that A008475(m) (sum of prime
 *            powers in factorization of m) is composite; found by linear
 *            search
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A008475_sopfr(uint64_t t)
{
    uint64_t sum = 0;
    if (t <= 1) return 0;
    if ((t & 1ULL) == 0) {
        uint64_t pw = 1;
        while ((t & 1ULL) == 0) { t >>= 1; pw <<= 1; }
        sum += pw;
    }
    for (uint64_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) {
            uint64_t pw = 1;
            while (t % p == 0) { t /= p; pw *= p; }
            sum += pw;
        }
    }
    if (t > 1) sum += t;
    return sum;
}

static bool A163408_is_composite(uint64_t v)
{
    if (v < 4) return false;
    if ((v & 1ULL) == 0) return true;
    for (uint64_t p = 3; p <= v / p; p += 2)
        if (v % p == 0) return true;
    return false;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 1;
    while (count < (uint64_t)n) {
        ++m;
        if (A163408_is_composite(A008475_sopfr(m)))
            ++count;
    }
    return (seq_t)m;
}
