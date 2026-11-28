/*
 * A163770  Triangle read by rows interpolating the swinging subfactorial
 *          (A163650) with the swinging factorial (A056040).
 * https://oeis.org/A163770
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Sum_{i=k..n} (-1)^(n-i)*binomial(n-k,n-i)*i$, i$ =
 *            swinging factorial A056040; triangle read by rows, row n has
 *            entries k=0..n
 * Range:     i8 n <= 20, i16 n <= 65, i32 n <= 209, i64 n <= 819,
 *            i128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A163770_swing(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    idx_t m = n / 2;
    seq_t res = (seq_t)1;
    for (idx_t k = 1; k <= m; ++k) {
        res = res * (seq_t)(m + k) / (seq_t)k;
    }
    if ((n & 1U) == 0)
        return res;
    return res * (seq_t)n;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t m = r - k;

    seq_t sum = (seq_t)0;
    seq_t c = (seq_t)1; /* binomial(m, j), j = r - i */
    for (idx_t j = 0; j <= m; ++j) {
        idx_t i = r - j;
        seq_t term = c * A163770_swing(i);
        if (j & 1U)
            sum -= term;
        else
            sum += term;
        c = c * (seq_t)(m - j) / (seq_t)(j + 1);
    }
    return sum;
}
