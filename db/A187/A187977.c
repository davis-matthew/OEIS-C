/*
 * A187977  Positions of 0 in A187976; complement of A187978.
 * https://oeis.org/A187977
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor((k+6)*sqrt(2)) - floor(k*sqrt(2))
 *            - 8 = 0 (A187976(k) = 0); found by linear search using integer
 *            square roots
 * Range:     u8 n <= 3, u16 n <= 91, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 7250
 * Validated: full, timeout, 7250 terms through n = 7250 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A187977_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t r = 0;
    seq_t bit = 1;
    while (bit <= (x >> 2)) bit <<= 2;
    while (bit != 0) {
        if (x >= r + bit) {
            x -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return r;
}

static seq_t A187977_fl(idx_t k)
{
    seq_t s = (seq_t)k;
    return A187977_isqrt((seq_t)2 * s * s);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n) {
        k++;
        seq_t d = A187977_fl(k + 6) - A187977_fl(k);
        if (d == (seq_t)8) count++;
    }
    return (seq_t)k;
}
