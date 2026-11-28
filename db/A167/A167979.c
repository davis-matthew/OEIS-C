/*
 * A167979  Linearize the arrays A099627 A124922 ... defined in A167204 and
 *          based on A161924 then concatenate to form a new table.
 * https://oeis.org/A167979
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, uned
 * Formula:   table rows j>=1 read by antidiagonals (row1 first). Row 1 =
 *            A099627 flattened: 2^(g-1)+2^t-1; row j>=2: k-th term (group g,
 *            t=k-g(g-1)/2-1) = 2^(g+e)-1 + (2j-1)*2^t, e=bitlength(2j-1)-1
 *            (A124922 for j=2)
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    /* antidiagonal d: d(d-1)/2 < n <= d(d+1)/2 */
    idx_t d = 1;
    while (d * (d + 1) / 2 < n) d++;
    idx_t i = n - d * (d - 1) / 2;   /* 1..d, row index */
    idx_t j = i;
    idx_t k = d + 1 - i;             /* column index */

    /* group g with g(g-1)/2 < k <= g(g+1)/2 */
    idx_t g = 1;
    while (g * (g + 1) / 2 < k) g++;
    idx_t t = k - g * (g - 1) / 2 - 1;

    seq_t one = 1;
    if (j == 1) {
        return (one << (g - 1)) + (one << t) - 1;
    }
    idx_t c = 2 * j - 1;
    idx_t e = 0;
    idx_t cc = c;
    while (cc > 1) { cc >>= 1; e++; }   /* e = bitlength(c) - 1 */
    return (one << (g + e)) - 1 + (seq_t)c * (one << t);
}
