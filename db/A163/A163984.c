/*
 * A163984  First differences of A056737.
 * https://oeis.org/A163984
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = A056737(n+1) - A056737(n), where A056737(n) = t - d for
 *            the divisor pair d <= sqrt(n) <= t = n/d with d largest (search
 *            downward from isqrt(n))
 * Range:     i8 n <= 86, i16 n <= 86, i32 n <= 86, i64 n <= 86, i128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A163984_isqrt(idx_t n)
{
    idx_t low = 0, high = n < 4294967296ULL ? n : 4294967296ULL, ans = 0;
    while (low <= high) {
        idx_t mid = low + ((high - low) >> 1);
        __uint128_t sq = (__uint128_t)mid * mid;
        if (sq <= n) {
            ans = mid;
            low = mid + 1;
        } else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return ans;
}

static seq_t A056737_a(idx_t n)
{
    idx_t d = A163984_isqrt(n);
    while (d > 1) {
        if (n % d == 0) break;
        d--;
    }
    if (d == 0) d = 1;
    idx_t t = n / d;
    return (seq_t)(t - d);
}

seq_t a(idx_t n)
{
    return A056737_a(n + 1) - A056737_a(n);
}
