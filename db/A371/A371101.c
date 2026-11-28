/*
 * A371101  Array A read by upward antidiagonals in which the entry A(n,k) =
 *          A371092(A371100(n, k)), n,k >= 1.
 * https://oeis.org/A371101
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A371092(A371100(n)), where A371100(i,j) = 4^i*c +
 *            (4^i-1)/3 with c = 6j-1 (i odd) or 6j-5 (i even). Then
 *            3*A371100(i,j)+1 = 4^i*(3c+1), so the odd part is that of 3c+1,
 *            and a(n) = floor((oddpart(3c+1)+5)/6)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t s = 2;
    idx_t count = 1;
    while (count < n) {
        ++s;
        count += s - 1;
    }
    idx_t total_before = count - (s - 1);
    idx_t offset = n - total_before - 1;
    idx_t i = s - 1 - offset;
    idx_t j = 1 + offset;

    seq_t c;
    if (i & 1)
        c = (seq_t)6 * (seq_t)j - 1;
    else
        c = (seq_t)6 * (seq_t)j - 5;

    seq_t x = c * 3 + 1;
    while ((x & 1) == 0)
        x >>= 1;
    return (x + 5) / 6;
}
