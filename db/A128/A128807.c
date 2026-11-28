/*
 * A128807  A115361 * A007318.
 * https://oeis.org/A128807
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j} A115361(n,j)*C(j,k), i.e. T(n,k) = Sum_{i>=0,
 *            2^i | (n+1)} C((n+1)/2^i - 1, k); a(m) = T(r,k) with m =
 *            r(r+1)/2 + k
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A128807_binom(idx_t j, idx_t k) {
    if (k > j) return 0;
    if (k > j - k) k = j - k;
    seq_t result = 1;
    for (idx_t i = 0; i < k; i++) {
        seq_t den = (seq_t)(i + 1);
        seq_t g = gcd(result, den);
        seq_t d = den / g;
        result = (result / g) * ((seq_t)(j - i) / d);
    }
    return result;
}

seq_t a(idx_t n) {
    idx_t r = 0, start = 0;
    while (start + r + 1 <= n) {
        start += r + 1;
        r++;
    }
    idx_t k = n - start;
    idx_t m = r + 1;
    seq_t total = 0;
    for (;;) {
        total += A128807_binom(m - 1, k);
        if (m & 1) break;
        m >>= 1;
    }
    return total;
}
