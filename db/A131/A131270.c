/*
 * A131270  Triangle T(n,k) = 2*A046854(n,k) - 1, read by rows.
 * https://oeis.org/A131270
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = 2*binomial(floor((r+k)/2), k) - 1, where n =
 *            r*(r+1)/2 + k, 0 <= k <= r
 * Range:     u8 n <= 110, u16 n <= 360, u32 n <= 1245, u64 n <= 4695,
 *            u128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

/* binomial(m, k) computed multiplicatively; reduce by gcd first so the
   intermediate values never exceed the result */
static seq_t A131270_binom(idx_t m, idx_t k)
{
    if (k > m) return (seq_t)0;
    idx_t kk = (k < m - k) ? k : (m - k);
    seq_t res = 1;
    for (idx_t i = 1; i <= kk; ++i) {
        seq_t num = (seq_t)(m - kk + i);
        seq_t den = (seq_t)i;
        seq_t g = gcd(res, den);
        res /= g;
        den /= g;
        num /= den;          /* den now divides num exactly */
        res *= num;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t rem = n;
    while (rem >= r + 1) {
        rem -= r + 1;
        ++r;
    }
    idx_t k = rem;
    idx_t m = (r + k) / 2;
    return (seq_t)2 * A131270_binom(m, k) - 1;
}
