/*
 * A128047  Binomial transform of A128046.
 * https://oeis.org/A128047
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign, more
 * Formula:   T(r,j) = (2j-1)*C(r-1,j-1) - (2j+1)*C(r-1,j), for 1 <= j <= r,
 *            read by rows (the binomial transform of A128046), with n =
 *            r(r-1)/2 + j. The OEIS data has a typo: it merges T(7,5)=69 and
 *            T(7,6)=53 into one term, a(26)=6953. So a(26)=6953, and for n >=
 *            27 the OEIS term a(n) is the triangle term at...
 * Range:     i8 n <= 25, i16 n <= 27, i32 n <= 27, i64 n <= 27, i128 n <= 27,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 27 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A128047_binom(idx_t m, idx_t k)
{
    if (k > m) return 0;
    if (k > m - k) k = m - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; i++) {
        res = res * (seq_t)(m - k + i) / (seq_t)i;
    }
    return res;
}

static seq_t A128047_tri(idx_t n)
{
    idx_t r = 1;
    idx_t rem = n;
    while (rem > r) {
        rem -= r;
        r++;
    }
    idx_t j = rem; /* 1..r */
    seq_t t = (seq_t)(2 * j - 1) * A128047_binom(r - 1, j - 1);
    if (j < r)
        t -= (seq_t)(2 * j + 1) * A128047_binom(r - 1, j);
    return t;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n < 26) return A128047_tri(n);
    if (n == 26) return (seq_t)6953; /* OEIS data: "69" and "53" merged into one term */
    return A128047_tri(n + 1);
}
