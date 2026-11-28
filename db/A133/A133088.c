/*
 * A133088  A007318^(-1) * A133080.
 * https://oeis.org/A133088
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = (-1)^(n-k)*C(n,k) + [k even,
 *            k<n]*(-1)^(n-k-1)*C(n,k+1); a(m) = T(r,k) with m = r*(r+1)/2 +
 *            k, 0 <= k <= r (inverse binomial transform of the columns of
 *            A133080)
 * Range:     i8 n <= 58, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

static seq_t A133088_binom(idx_t r, idx_t k) {
    if (k > r) return 0;
    if (k > r - k) k = r - k;
    seq_t res = 1;
    for (idx_t i = 0; i < k; i++) {
        res = res * (seq_t)(r - i) / (seq_t)(i + 1);
    }
    return res;
}

seq_t a(idx_t n) {
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    while (r > 0 && r * (r + 1) / 2 > n) r--;
    idx_t k = n - r * (r + 1) / 2;

    seq_t c = A133088_binom(r, k);
    seq_t res = ((r - k) & 1) ? -c : c;
    if (k < r && (k & 1) == 0) {
        seq_t c2 = c * (seq_t)(r - k) / (seq_t)(k + 1);
        /* sign (-1)^(r-k-1) */
        res += (((r - k - 1) & 1) ? -c2 : c2);
    }
    return res;
}
