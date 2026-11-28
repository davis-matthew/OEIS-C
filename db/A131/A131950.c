/*
 * A131950  A002024 + A131821 + A007318 - 2*A000012 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A131950
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = (r+1) + A131821(r,k) + C(r,k) - 2, where A131821(r,k) =
 *            r+1 if k = 0 or k = r, else 1; a(n) = T(r,k) with n = r*(r+1)/2
 *            + k, 0 <= k <= r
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
    idx_t kk = (k > r - k) ? (r - k) : k;

    seq_t c = 1;
    for (idx_t i = 0; i < kk; i++) {
        seq_t den = (seq_t)(i + 1);
        seq_t g = gcd(c, den);
        seq_t d = den / g;
        c = (c / g) * ((seq_t)(r - i) / d);
    }

    seq_t m = (seq_t)r + 1;
    seq_t mid = (k == 0 || k == r) ? m : (seq_t)1;
    return m + mid + c - 2;
}
