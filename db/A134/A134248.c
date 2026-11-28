/*
 * A134248  M * A007318, M = a triangle by rows, n-th row = (n-1) zeros
 *          followed by T(n), 1.
 * https://oeis.org/A134248
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = r*(r+1)/2 * C(r-1,k) + C(r,k) for r >= 1, T(0,0) = 1;
 *            a(n) = T(r,k) with n = r*(r+1)/2 + k, 0 <= k <= r
 * Range:     u8 n <= 29, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   gcd, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/isqrt_u64.h"

static seq_t A134248_binom(idx_t r, idx_t k) {
    if (k > r) return 0;
    if (k > r - k) k = r - k;
    seq_t result = 1;
    for (idx_t i = 0; i < k; i++) {
        seq_t den = (seq_t)(i + 1);
        seq_t g = gcd(result, den);
        seq_t d = den / g;
        result = (result / g) * ((seq_t)(r - i) / d);
    }
    return result;
}

seq_t a(idx_t n) {
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    while (r > 0 && r * (r + 1) / 2 > n)
        r--;
    idx_t k = n - r * (r + 1) / 2;

    if (r == 0) return 1;

    seq_t t = ((r % 2 == 0) ? (seq_t)(r / 2) * ((seq_t)r + 1)
                            : (seq_t)r * (seq_t)((r + 1) / 2));
    return t * A134248_binom(r - 1, k) + A134248_binom(r, k);
}
