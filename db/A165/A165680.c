/*
 * A165680  Triangle of the divisors of the coefficients of triangles A138771
 *          and A165675.
 * https://oeis.org/A165680
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   a(n) = max(k-1,0)! where n is the k-th entry (k=0..r-1) of row r
 *            of the triangle (row r has r terms); i.e. rows 1; 1,1; 1,1,1;
 *            1,1,1,2; 1,1,1,2,6;
 * Range:     u8 n <= 35, u16 n <= 65, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t start = 1; /* index of first entry of row r */
    while (start + r <= n) {
        start += r;
        r++;
    }
    idx_t k = n - start;
    seq_t res = 1;
    if (k >= 2) {
        for (idx_t i = 2; i <= k - 1; i++)
            res *= (seq_t)i;
    }
    return res;
}
