/*
 * A371103  Array A read by upward antidiagonals in which the entry A(n,k) in
 *          row n and column k is defined by A(n, k) = A371092(A371102(n, k)),
 *          n,k >= 1.
 * https://oeis.org/A371103
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   A(n,k) = (T^(n-1)(6k-1) + 5)/6, where T(x) = A000265(3x+1) is
 *            the odd part of 3x+1 (Collatz map on odd numbers). This holds
 *            because 3*A371094(x)+1 = 4^e*(3*o+1) with o = A000265(3x+1), so
 *            the odd part of 3*A371102(n,k)+1 is T^(n-1)(6k-1). Read by
 *            upward antidiagonals
 * Range:     u8 n <= 62, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A371103_T(seq_t x)
{
    seq_t m = 3 * x + 1;
    if (m == 0) return 0;
    while ((m & 1) == 0) m >>= 1;
    return m;
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    idx_t start = 0;
    while (start + d < n) {
        start += d;
        d++;
    }
    idx_t col = n - start;      /* 1..d */
    idx_t row = d - col + 1;
    seq_t o = 6 * (seq_t)col - 1;
    for (idx_t r = 1; r < row; r++) {
        o = A371103_T(o);
        if (o == 0) break;
    }
    return (o + 5) / 6;
}
