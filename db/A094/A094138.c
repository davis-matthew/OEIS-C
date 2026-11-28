/*
 * A094138  Values x+y of smallest pair (x,y) satisfying x^2 - 2*y^2=-+d,
 *          where d=A058529(n).
 * https://oeis.org/A094138
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = x+y minimal with x^2-2*y^2 = +-d, x,y>=1, d=A058529(n)
 *            (numbers with all prime factors == +-1 mod 8); found by search
 *            over x+y, ties by smaller x
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A094138_good(uint64_t k)
{
    if (k < 1) return false;
    while ((k & 1) == 0) return false;
    for (uint64_t p = 3; p * p <= k; p += 2) {
        if (k % p == 0) {
            uint64_t r = p % 8;
            if (r != 1 && r != 7) return false;
            while (k % p == 0) k /= p;
        }
    }
    if (k > 1) {
        uint64_t r = k % 8;
        if (r != 1 && r != 7) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, d = 0;
    while (cnt < (uint64_t)n) {
        d++;
        if (A094138_good(d)) cnt++;
    }
    for (uint64_t s = 2;; s++) {
        for (uint64_t x = 1; x < s; x++) {
            uint64_t y = s - x;
            long long v = (long long)(x * x) - 2LL * (long long)(y * y);
            if (v < 0) v = -v;
            if ((uint64_t)v == d) return (seq_t)s;
        }
    }
}
