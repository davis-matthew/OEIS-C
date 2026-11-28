/*
 * A031298  Triangle T(n,k): write n in base 10, reverse order of digits.
 * https://oeis.org/A031298
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, tabf, less, look
 * Formula:   flattened triangle; row m (m>=0) lists the decimal digits of m
 *            in reverse order, T(m,k) = floor(m/10^(k-1)) mod 10, k =
 *            1..A055642(m)
 * Range:     u8 n <= 8893, u16 n <= 8893, u32 n <= 8893, u64 n <= 8893,
 *            u128 n <= 8893, big any n
 * Validated: full, pass, 8894 terms through n = 8893 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t d = 1;
    idx_t start = 0;      /* first row with d digits */
    idx_t count = 10;     /* number of rows with d digits */
    while (1)
    {
        idx_t terms = count * d;
        if (n < terms)
        {
            idx_t row = start + n / d;
            idx_t col = n % d;
            while (col > 0)
            {
                row /= 10;
                col--;
            }
            return (seq_t)(row % 10);
        }
        n -= terms;
        d++;
        if (d == 2)
            start = 10;
        else
            start *= 10;
        count = start * 9;
    }
}
