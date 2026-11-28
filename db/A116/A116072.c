/*
 * A116072  Central terms of triangle A116071, which equals Pascal's triangle
 *          to the matrix power of Pascal's triangle.
 * https://oeis.org/A116072
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n+1)*A000108(n)*A000248(n), with A000108(n) =
 *            binomial(2n,n)/(n+1) and A000248(n) = Sum_{k=0..n}
 *            binomial(n,k)*(n-k)^k
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 14, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   gcd_u64, ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"
#include "../utils/ipow_idx.h"

static seq_t A000108_a(idx_t n)
{
    seq_t c = 1;
    idx_t k;
    for (k = 1; k <= n; k++) {
        unsigned long long m = 2ULL * (2ULL * (unsigned long long)k - 1ULL);
        unsigned long long d = (unsigned long long)k + 1ULL;
        unsigned long long r = (unsigned long long)(c % (seq_t)d);
        unsigned long long g = gcd_u64(d, r);
        c /= (seq_t)g;
        d /= g;
        c *= (seq_t)(m / d);
    }
    return c;
}

static seq_t A000248_a(idx_t n)
{
    seq_t s = 0;
    seq_t c = 1;
    idx_t k;
    for (k = 0; k <= n; k++) {
        if (k > 0) c = c * (seq_t)(n - k + 1) / (seq_t)k;
        s += c * ipow_idx((seq_t)(n - k), k);
    }
    return s;
}

seq_t a(idx_t n)
{
    seq_t cb = A000108_a(n) * (seq_t)(n + 1);
    return cb * A000248_a(n);
}
