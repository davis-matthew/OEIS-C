/*
 * A136097  a(n) = A135951(n) /[(2^(n+1)-1) * 2^(n*(n-1)/2)].
 * https://oeis.org/A136097
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (-1)^n * [2n,n]_2 / [n+1]_2 = (-1)^n * Product_{i=2..n}
 *            (2^(n+i)-1)/(2^i-1) (q-Catalan number for q = 2, the factor
 *            2^(n(n-1)/2) of A135951 cancels; a(0) = 1)
 * Range:     i8 n <= 3, i16 n <= 4, i32 n <= 6, i64 n <= 8, i128 n <= 11,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   gcd, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/pow2.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    seq_t res = 1;
    seq_t D = 1;               /* pending (not yet divided) denominator */
    for (idx_t i = 2; i <= n; ++i) {
        seq_t num = pow2(n + i) - 1;
        D *= (pow2(i) - 1);
        seq_t g = gcd(num, D);
        num /= g;
        D /= g;
        g = gcd(res, D);
        res /= g;
        D /= g;
        res *= num;
    }
    if (D != 1) res /= D;      /* D is 1 here; product is an integer */
    if (n & 1) res = -res;
    return res;
}
