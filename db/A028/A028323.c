/*
 * A028323  Elements to the right of the central elements of the 5-Pascal
 *          triangle A028313.
 * https://oeis.org/A028323
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabf
 * Formula:   a(n) = A028313(r,k) = binomial(r,k) + 3*binomial(r-2,k-1), where
 *            row m of this triangle (m >= 0, m+1 = r) holds k =
 *            floor(r/2)+1..r; row m has floor(m/2)+1 terms
 * Range:     u8 n <= 24, u16 n <= 80, u32 n <= 305, u64 n <= 1121,
 *            u128 n <= 2600, big any n
 * Validated: full, pass, 2601 terms through n = 2600 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A028323_binom(idx_t n, idx_t k)
{
    if (k > n) return 0;
    if (k == 0 || k == n) return 1;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t i = 1; i <= k; ++i)
    {
        seq_t num = (seq_t)(n - k + i);
        seq_t den = (seq_t)i;
        seq_t g = gcd(num, den);
        num /= g;
        den /= g;
        g = gcd(res, den);
        res /= g;
        den /= g;
        res *= num;
        res /= den;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t m = 0;
    idx_t rem = n;
    while (rem >= m / 2 + 1)
    {
        rem -= m / 2 + 1;
        ++m;
    }
    idx_t r = m + 1;
    idx_t k = r / 2 + 1 + rem;
    if (r < 2) return 1;
    seq_t val = A028323_binom(r, k);
    val += (seq_t)3 * A028323_binom(r - 2, k - 1);
    return val;
}
