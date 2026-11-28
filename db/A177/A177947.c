/*
 * A177947  A symmetrical triangle sequence based on the beta function inverse
 *          and the spotlight tile A051601 as antidiagonal: t(n,m) =
 *          1/Integrate[(-1 + t)^n/t^(m + n + 2), {t, 1, Infinity}] - (-2
 *          Binomial[m + n, m] + Binomial[2 + m + n, 1 + m]).
 * https://oeis.org/A177947
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, uned
 * Formula:   a(n) = T(r,k) = (r+3)*binomial(r,k) - binomial(r+2,k+1), where n
 *            = r*(r+1)/2 + k, 0 <= k <= r (row r of the triangle)
 * Range:     u8 n <= 38, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A177947_binom(idx_t n, idx_t k)
{
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t i = 0; i < k; ++i) {
        res = res * (seq_t)(n - i) / (seq_t)(i + 1);
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (n > r) {
        n -= r + 1;
        r++;
    }
    idx_t k = n;
    seq_t b1 = A177947_binom(r, k);
    seq_t b2 = A177947_binom(r + 2, k + 1);
    return ((seq_t)r + 3) * b1 - b2;
}
