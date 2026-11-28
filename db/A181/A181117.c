/*
 * A181117  Triangle T(n,k) read by rows. T(n,k) = A046644(A126988).
 * https://oeis.org/A181117
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A046644(n/k) if k divides n, else 0; A046644(m) =
 *            prod_{p^e || m} 2^(v_2(e!)+e), A046644(1) = 1
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/pow2.h"

static idx_t A046644_v2_factorial(idx_t e)
{
    idx_t v = 0;
    while (e > 1) {
        e /= 2;
        v += e;
    }
    return v;
}

static seq_t A046644_a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;
    idx_t temp = n;
    idx_t sum = 0;
    for (idx_t p = 2; p * p <= temp; ++p) {
        if (temp % p == 0) {
            idx_t e = 0;
            while (temp % p == 0) {
                temp /= p;
                ++e;
            }
            sum += A046644_v2_factorial(e) + e;
        }
    }
    if (temp > 1)
        sum += A046644_v2_factorial(1) + 1;   /* exponent 1: v2(1!) + 1 = 1 */
    return pow2(sum);
}

seq_t a(idx_t n)
{
    idx_t low = 1, high = n;
    while (low < high) {
        idx_t mid = low + (high - low) / 2;
        __int128 tri = (__int128)mid * (mid + 1) / 2;
        if (tri >= (__int128)n)
            high = mid;
        else
            low = mid + 1;
    }
    idx_t r = low;
    __int128 prev = (__int128)(r - 1) * r / 2;
    idx_t c = n - (idx_t)prev;
    if (c == 0 || r % c != 0)
        return (seq_t)0;
    return A046644_a(r / c);
}
