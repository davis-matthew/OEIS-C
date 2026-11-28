/*
 * A126575  a(n) = numerator of the sum of reciprocals of the terms in n-th
 *          row of triangle A126571.
 * https://oeis.org/A126575
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  frac, nonn
 * Formula:   a(n) = numerator of Sum_{m=1..n} 1/t(n,m), where t(n,m) is the
 *            n-th positive integer coprime to m (row n of A126571)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 14, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   gcd, gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/gcd.h"
#include "../utils/gcd_u64.h"

static uint64_t A126575_kth_coprime(uint64_t k, uint64_t m) {
    uint64_t num = 0, count = 0;
    while (count < k) {
        ++num;
        if (gcd_u64(m, num) == 1) ++count;
    }
    return num;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t num = 0, den = 1;
    for (uint64_t m = 1; m <= (uint64_t)n; ++m) {
        seq_t t = (seq_t)A126575_kth_coprime((uint64_t)n, m);
        seq_t g = gcd(den, t);
        seq_t l = den / g * t;          /* lcm(den, t) */
        num = num * (l / den) + l / t;
        den = l;
        seq_t h = gcd(num, den);
        if (h > 1) { num /= h; den /= h; }
    }
    return num;
}
