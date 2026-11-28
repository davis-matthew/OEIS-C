/*
 * A126576  a(n) = denominator of the sum of reciprocals of the terms in n-th
 *          row of triangle A126571.
 * https://oeis.org/A126576
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  frac, nonn
 * Formula:   a(n) = denominator of Sum_{m=1..n} 1/t(n,m), where t(n,m) is the
 *            n-th positive integer coprime to m (row n of A126571). Computed
 *            by direct search and exact fraction addition
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 14, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   gcd, gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/gcd_u64.h"

static uint64_t A126576_kth_coprime(uint64_t k, uint64_t m) {
    uint64_t num = 1, count = 0;
    while (1) {
        if (gcd_u64(m, num) == 1) {
            ++count;
            if (count == k) return num;
        }
        ++num;
    }
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    seq_t N = 0, D = 1;
    for (uint64_t m = 1; m <= (uint64_t)n; m++) {
        seq_t t = (seq_t)A126576_kth_coprime((uint64_t)n, m);
        seq_t g = gcd(D, t);
        seq_t dg = D / g;
        seq_t num = N * (t / g) + dg;
        seq_t den = dg * t;
        seq_t g2 = gcd(num, g);
        if (g2 > 1) {
            num = num / g2;
            den = den / g2;
        }
        N = num;
        D = den;
    }
    return D;
}
