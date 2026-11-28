/*
 * A078490  Sorted A079341.
 * https://oeis.org/A078490
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = n-th smallest of the 91 entries T(i,j) = gcd(C(24,i),
 *            C(24,j)), 0<=i<=j<=12 (A079341), sorted ascending; 0 beyond n=90
 * Range:     u8 n <= 33, u16 n <= 76, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: full, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A078490_binom24(uint64_t n)
{
    if (n > 24) return 0;
    uint64_t k = n;
    if (k > 12) k = 24 - k;
    uint64_t res = 1;
    for (uint64_t i = 1; i <= k; ++i) {
        res = res * (24 - k + i) / i;
    }
    return res;
}

static uint64_t A078490_gcd(uint64_t x, uint64_t y)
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
    uint64_t v[91];
    int cnt = 0;
    for (uint64_t i = 0; i <= 12; ++i) {
        for (uint64_t j = i; j <= 12; ++j) {
            uint64_t g = A078490_gcd(A078490_binom24(i), A078490_binom24(j));
            int p = cnt++;
            while (p > 0 && v[p - 1] > g) {
                v[p] = v[p - 1];
                --p;
            }
            v[p] = g;
        }
    }
    if (n >= 91) return (seq_t)0;
    return (seq_t)v[(int)n];
}
