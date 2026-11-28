/*
 * A077668  Last term of row n of A077667.
 * https://oeis.org/A077668
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = k-th smallest m with gcd(k,m)>1, m not dividing k, k not
 *            dividing m, where k = n-th composite number (4,6,8,9,...);
 *            computed by direct search
 * Range:     u8 n <= 32, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A077668_composite(uint64_t x)
{
    if (x < 4) return false;
    for (uint64_t d = 2; d * d <= x; d++)
        if (x % d == 0) return true;
    return false;
}

static uint64_t A077668_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, k = 3;
    while (cnt < (uint64_t)n) {
        k++;
        if (A077668_composite(k)) cnt++;
    }
    uint64_t found = 0, m = 1, last = 0;
    while (found < k) {
        m++;
        if (A077668_gcd(k, m) > 1 && (k % m) != 0 && (m % k) != 0) {
            found++;
            last = m;
        }
    }
    return (seq_t)last;
}
