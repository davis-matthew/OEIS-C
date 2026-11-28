/*
 * A142882  First trisection of A120070.
 * https://oeis.org/A142882
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = A120070(3n-2), where A120070 is the triangle T(m,r) = m^2
 *            - r^2 (m>=2, 1<=r<=m-1) read by rows
 * Range:     u8 n <= 40, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t p = 3 * (n - 1);          /* zero-based index in flattened triangle */
    idx_t m = 2, prev = 0;
    while (p >= prev + (m - 1)) {
        prev += m - 1;
        ++m;
    }
    idx_t r = p - prev + 1;
    return (seq_t)m * (seq_t)m - (seq_t)r * (seq_t)r;
}
