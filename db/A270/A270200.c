/*
 * A270200  a(0) = 0; for n >= 1, a(n) = A054429(A005187(1+A054429(n-1))).
 * https://oeis.org/A270200
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0) = 0; for n >= 1, a(n) = A054429(A005187(1+A054429(n-1)))
 * Range:     u8 n <= 128, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A270200_rev(seq_t x)
{
    if (x == 0) return (seq_t)0;
    seq_t s = 1;
    while (s <= x / 2) s <<= 1;
    seq_t last = s + (s - 1);
    return last - (x - s);
}

static seq_t A270200_tri(seq_t n)
{
    seq_t result = 0;
    seq_t p = n;
    while (p > 0) {
        result += p;
        p >>= 1;
    }
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t m = A270200_rev((seq_t)(n - 1));
    m = m + 1;
    return A270200_rev(A270200_tri(m));
}
