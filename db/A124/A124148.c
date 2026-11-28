/*
 * A124148  Fibonacci triangle read by rows; the triangles below read by rows.
 *          Analog of A124171.
 * https://oeis.org/A124148
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabf
 * Formula:   a(n) = F(v(n)) where v(n) = A124171(n): row r (Tetra(r-1) < n <=
 *            Tetra(r)) is the concatenation of 1..k for k=1..r; F = Fibonacci
 *            (F(0)=0, F(1)=1)
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* find row r: cumulative sum of triangular numbers */
    idx_t r = 0, tri = 0, tot = 0;
    while (1) {
        idx_t nt = tri + r + 1;      /* T_{r+1} */
        if (tot > n - 1 || n - 1 - tot < nt) {
            /* n lies in row r+1 */
            break;
        }
        tot += nt;
        tri = nt;
        r++;
    }
    idx_t m = n - tot;               /* position within row, 1..T_{r+1} */
    /* find sub-block k: values 1..k */
    idx_t k = 1, t = 0;
    while (m > t + k) {
        t += k;
        k++;
    }
    idx_t v = m - t;                 /* value of A124171(n) */

    seq_t x = 0, y = 1;
    idx_t i;
    for (i = 0; i < v; i++) {
        seq_t s = x + y;
        x = y;
        y = s;
    }
    return x;
}
