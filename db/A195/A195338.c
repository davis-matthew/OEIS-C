/*
 * A195338  a(n) = A091137(n) / A016116(n).
 * https://oeis.org/A195338
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A091137(n)/A016116(n) = 2^ceil(n/2) * Product_{3 <= p <=
 *            n+1, p prime} p^floor(n/(p-1))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A195338_isprime(uint64_t p) {
    if (p < 2) return false;
    for (uint64_t d = 2; d * d <= p; d++)
        if (p % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    seq_t result = (seq_t)1;
    for (idx_t p = 2; p <= n + 1; p++) {
        if (!A195338_isprime((uint64_t)p)) continue;
        idx_t e = n / (p - 1);
        if (p == 2) e = n - n / 2;
        for (idx_t k = 0; k < e; k++) result *= (seq_t)p;
    }
    return result;
}
