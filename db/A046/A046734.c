/*
 * A046734  Period of A000213 mod n.
 * https://oeis.org/A046734
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>0 with T(k) == T(0), T(k+1) == T(1), T(k+2) ==
 *            T(2) (mod n), where T is A000213: T(i) = T(i-1) + T(i-2) +
 *            T(i-3), T(0) = T(1) = T(2) = 1. Found by direct iteration of the
 *            state
 * Range:     u8 n <= 14, u16 n <= 194, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A046734_addm(seq_t x, seq_t y, seq_t m)
{
    /* x, y < m; avoids overflow of x + y */
    if (x >= m - y) return x - (m - y);
    return x + y;
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    seq_t s0 = (seq_t)1 % m, s1 = s0, s2 = s0;
    seq_t x = s0, y = s1, z = s2;
    idx_t k = 0;
    for (;;) {
        seq_t t = A046734_addm(A046734_addm(x, y, m), z, m);
        x = y;
        y = z;
        z = t;
        k++;
        if (x == s0 && y == s1 && z == s2) break;
    }
    return (seq_t)k;
}
