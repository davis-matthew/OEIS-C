/*
 * A121908  S-D transform of Catalan numbers A000108.
 * https://oeis.org/A121908
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A051159(n,k)*A000108(k), where A051159(n,k)
 *            = binomial(n mod 2, k mod 2)*binomial(floor(n/2), floor(k/2))
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 19, u64 n <= 35, u128 n <= 67,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"

seq_t a(idx_t n)
{
    idx_t m = n / 2;
    int n_odd = (int)(n & 1ULL);
    seq_t c = 1;   /* Catalan(k) */
    seq_t b = 1;   /* binomial(m, k/2) */
    seq_t sum = 0;
    idx_t k;
    for (k = 0; k <= n; k++) {
        if (k >= 1) {
            unsigned long long mm = 2ULL * (2ULL * (unsigned long long)k - 1ULL);
            unsigned long long d = (unsigned long long)k + 1ULL;
            unsigned long long r = (unsigned long long)(c % (seq_t)d);
            unsigned long long g = gcd_u64(d, r);
            c /= (seq_t)g;
            d /= g;
            c *= (seq_t)(mm / d);
        }
        if ((k & 1ULL) == 0 && k >= 2) {
            idx_t j = k / 2;
            if (j > m) {
                b = 0;
            } else {
                unsigned long long d = (unsigned long long)j;
                unsigned long long num = (unsigned long long)(m - j + 1);
                unsigned long long r = (unsigned long long)(b % (seq_t)d);
                unsigned long long g = gcd_u64(d, r);
                b /= (seq_t)g;
                d /= g;
                b *= (seq_t)(num / d);
            }
        }
        if ((k & 1ULL) && !n_odd)
            continue;
        if (b == 0)
            continue;
        sum += b * c;
    }
    return sum;
}
