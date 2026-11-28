/*
 * A281368  Index of first appearance of n in the triangular-based nachos
 *          numbers A281367.
 * https://oeis.org/A281368
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(n-1) + k*(k+1)*(k+2)/6, a(1) = 1, where k is the
 *            largest integer with k*(k+1)/2 <= a(n-1)
 * Range:     u8 n <= 7, u16 n <= 9, u32 n <= 10, u64 n <= 12, u128 n <= 14,
 *            big any n
 * Validated: full, pass, 22 terms through n = 22 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A281368_isqrt(seq_t v)
{
    if (v == 0) return 0;
    seq_t x = v / 2 + 1;
    while (1) {
        seq_t y = (x + v / x) / 2;
        if (y >= x) break;
        x = y;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t r = 1;
    for (idx_t i = 2; i <= n; i++) {
        seq_t k = A281368_isqrt(r * 2);
        while (k > 0 && k * (k + 1) / 2 > r) k--;
        while ((k + 1) * (k + 2) / 2 <= r) k++;
        seq_t t = k * (k + 1) / 2;
        r = r + t * (k + 2) / 3;
    }
    return r;
}
