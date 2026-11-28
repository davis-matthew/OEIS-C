/*
 * A135830  A000012(signed) * A049310 * A000012.
 * https://oeis.org/A135830
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=k..n} (-1)^(n-i) * Sum_{j=k..i, i+j even}
 *            binomial((i+j)/2, j), read by rows (n>=0, 0<=k<=n), a(m) =
 *            T(n,k) with m = n(n+1)/2 + k + 1
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/binomial.h"

static seq_t A135830_M(idx_t i, idx_t k)
{
    seq_t s = 0;
    for (idx_t j = k; j <= i; j++) {
        if (((i + j) & 1U) == 0)
            s += binomial((i + j) / 2, j);
    }
    return s;
}

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m) r++;
    idx_t k = m - r * (r + 1) / 2;

    seq_t pos = 0, neg = 0;
    for (idx_t i = k; i <= r; i++) {
        seq_t v = A135830_M(i, k);
        if (((r - i) & 1U) == 0) pos += v;
        else neg += v;
    }
    return pos - neg;
}
