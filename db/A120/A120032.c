/*
 * A120032  Denominators associated with A120031.
 * https://oeis.org/A120032
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator of reduced fraction x(n), x(0) = 1, x(2m+1) =
 *            x(2m)*(4m+1)/(4m+2), x(2m+2) = x(2m+1)*(4m+4)/(4m+3)
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 20, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n == 0u)
        return 1;

    seq_t num = 1;
    seq_t den = 1;

    for (idx_t k = 1; k <= n; ++k)
    {
        seq_t nf, df;

        if (k & 1u)
        {
            idx_t m = (k - 1u) >> 1;
            nf = (seq_t)(4 * m + 1);
            df = (seq_t)(4 * m + 2);
        }
        else
        {
            idx_t m = (k - 2u) >> 1;
            nf = (seq_t)(4 * m + 4);
            df = (seq_t)(4 * m + 3);
        }

        seq_t g1 = gcd(num, df);
        num /= g1;  df /= g1;

        seq_t g2 = gcd(den, nf);
        den /= g2;  nf /= g2;

        seq_t new_num = num * nf;
        seq_t new_den = den * df;

        seq_t g3 = gcd(new_num, new_den);
        num = new_num / g3;
        den = new_den / g3;
    }

    return den;
}
