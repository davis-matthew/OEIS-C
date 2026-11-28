/*
 * A379128  a(1) = 1; for n > 1, a(n) is the least odd number k such that
 *          A325567(k) = 2*n-1, or 0 if no such number exists.
 * https://oeis.org/A379128
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; for n>1, a(n) = least odd k with A325567(k) = 2n-1, else
 *            0. Computed by search: k = m*q (m=2n-1, odd q>=3) with carryless
 *            rev(m) x q = k, then checked that A325567(k) = m
 * Range:     u8 n <= 8, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A379128_rev(idx_t d)
{
    idx_t low = d & (~d + 1);
    return d ^ ((d - low) << 1);
}

static idx_t A379128_gf2(idx_t i, idx_t j)
{
    idx_t r = 0;
    while (j) {
        if (j & 1) r ^= i;
        i <<= 1;
        j >>= 1;
    }
    return r;
}

static idx_t A379128_A325567(idx_t n)
{
    idx_t q;
    if (n <= 1) return 1;
    for (q = 2; q <= n; q++) {
        if (n % q) continue;
        idx_t d = n / q;
        if (A379128_gf2(A379128_rev(d), q) == n)
            return d;
    }
    return 1;
}

seq_t a(idx_t n)
{
    idx_t m, r, q;
    if (n <= 1) return (seq_t)1;
    m = 2 * n - 1;
    r = A379128_rev(m);
    for (q = 3; q < ((idx_t)1 << 23); q += 2) {
        idx_t k = m * q;
        if (A379128_gf2(r, q) != k) continue;
        if (A379128_A325567(k) == m)
            return (seq_t)k;
    }
    return (seq_t)0;
}
