/*
 * A131948  Triangle T(n,k) = 2*A002024(n+1,k+1) + A007318(n,k) - 2, read by
 *          rows.
 * https://oeis.org/A131948
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 2*A002024(n+1,k+1) + C(n,k) - 2 = 2*n + binomial(n,k),
 *            0 <= k <= n; a(m) = T(r,k) with m = r*(r+1)/2 + k
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   gcd, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/isqrt_u64.h"

seq_t a(idx_t n) {
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    while (r > 0 && r * (r + 1) / 2 > n)
        r--;

    idx_t k = n - r * (r + 1) / 2;
    if (k > r - k)
        k = r - k;

    seq_t result = 1;
    for (idx_t i = 0; i < k; i++) {
        seq_t den = (seq_t)(i + 1);
        if (den == 0)
            break;
        seq_t g = gcd(result, den);
        seq_t d = den / g;
        result = (result / g) * ((seq_t)(r - i) / d);
    }
    return result + (seq_t)2 * (seq_t)r;
}
