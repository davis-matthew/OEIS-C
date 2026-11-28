/*
 * A047074  a(n) = Sum_{i=0..floor(n/2)} T(i,n-i), array T as in A047072.
 * https://oeis.org/A047074
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; for odd n, a(n) = binomial(n-1, (n-1)/2); * for even n
 *            = 2m > 0, a(n) = binomial(2m-1, m-1) + 2*C(m-1), * where C(k) =
 *            binomial(2k, k)/(k+1) is the k-th Catalan number
 * Range:     u8 n <= 11, u16 n <= 19, u32 n <= 35, u64 n <= 68, u128 n <= 132,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

/* Binomial coefficient computed multiplicatively.  Each step reduces by a gcd
 * first, so no intermediate value is larger than the final result. */
static seq_t A047074_binom(idx_t n, idx_t k)
{
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    seq_t r = 1;
    for (idx_t i = 1; i <= k; ++i) {
        seq_t num = (seq_t)(n - k + i);
        seq_t den = (seq_t)i;
        seq_t g = gcd(r, den);
        r /= g;
        den /= g;
        /* den is now coprime to r, so it must divide num */
        num /= den;
        r *= num;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    if (n & 1) return A047074_binom(n - 1, (n - 1) / 2);
    idx_t m = n / 2;
    seq_t s = A047074_binom(n - 1, m - 1);
    seq_t cat = A047074_binom(n - 2, m - 1) / (seq_t)m;
    return s + cat * 2;
}
