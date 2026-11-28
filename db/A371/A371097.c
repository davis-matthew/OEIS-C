/*
 * A371097  Array A read by upward antidiagonals in which the entry A(n,k) in
 *          row n and column k is defined by A(n, k) = A371092(A371095(n, k)),
 *          n,k >= 1.
 * https://oeis.org/A371097
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   a(n) = A371092(A371095(n,k)) = floor((R(v)+5)/6), where v =
 *            R^(row-1)(8k-7), R(x) = odd part of 3x+1; (row,k) read by upward
 *            antidiagonals
 * Range:     u8 n <= 50, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A371097_R(seq_t x)
{
    seq_t t = x * 3 + 1;
    while ((t & 1) == 0) t >>= 1;
    return t;
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    while (d * (d + 1) / 2 < n) d++;
    idx_t i = n - d * (d - 1) / 2;   /* column k, 1..d */
    idx_t row = d - i + 1;
    seq_t v = (seq_t)8 * (seq_t)i - 7;
    for (idx_t r = 1; r < row; r++) v = A371097_R(v);
    v = A371097_R(v);
    return (v + 5) / 6;
}
