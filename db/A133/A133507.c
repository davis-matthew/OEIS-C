/*
 * A133507  Numbers n such that powertrain(n) > n.
 * https://oeis.org/A133507
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th number m such that A133500(m) > m (search;
 *            powertrain computed with saturation)
 * Range:     u8 n <= 53, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A133507_sat_mul(uint64_t x, uint64_t y)
{
    if (x == 0 || y == 0) return 0;
    if (x > UINT64_MAX / y) return UINT64_MAX;
    return x * y;
}

static bool A133507_greater(uint64_t m)
{
    uint8_t rev[24];
    int d = 0;
    uint64_t t = m;
    while (t > 0) {
        rev[d++] = (uint8_t)(t % 10);
        t /= 10;
    }
    uint64_t res = 1;
    for (int i = 0; i + 1 < d; i += 2) {
        uint64_t base = rev[d - 1 - i];
        int e = rev[d - 2 - i];
        uint64_t p = 1;
        for (int k = 0; k < e; k++)
            p = A133507_sat_mul(p, base);
        res = A133507_sat_mul(res, p);
    }
    if (d % 2 == 1)
        res = A133507_sat_mul(res, rev[0]);
    return res > m;
}

seq_t a(idx_t n)
{
    static idx_t cached_n = 0;
    static uint64_t cached_m = 0;
    if (n < cached_n || cached_n == 0) {
        cached_n = 0;
        cached_m = 0;
    }
    while (cached_n < n) {
        cached_m++;
        if (A133507_greater(cached_m))
            cached_n++;
    }
    return (seq_t)cached_m;
}
