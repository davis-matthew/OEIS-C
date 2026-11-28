/*
 * A049819  a(n) = Max_{k=1..n} T(n,k), array T as in A049816.
 * https://oeis.org/A049819
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Max_{k=1..n} T(n,k), T(n,k) = number of nonzero
 *            remainders in the Euclidean algorithm on n and k (computed by
 *            direct search over k)
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A049819_steps(uint64_t x, uint64_t y)
{
    unsigned cnt = 0;
    while (y != 0) {
        uint64_t r = x % y;
        if (r != 0) cnt++;
        x = y;
        y = r;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    unsigned best = 0;
    uint64_t k;
    for (k = 1; k <= (uint64_t)n; k++) {
        unsigned c = A049819_steps((uint64_t)n, k);
        if (c > best) best = c;
    }
    return (seq_t)best;
}
