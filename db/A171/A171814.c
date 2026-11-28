/*
 * A171814  Triangle T : T(n,k)= A007318(n,k)*A001700(n-k).
 * https://oeis.org/A171814
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = binomial(n,k) * binomial(2*(n-k)+1, n-k), 0 <= k <= n;
 *            a(m) = T(r,k) with m = r*(r+1)/2 + k
 * Range:     u8 n <= 14, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   gcd, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/isqrt_u64.h"

static seq_t A007318_a(idx_t r, idx_t k) {
    if (k > r - k)
        k = r - k;
    seq_t result = 1;
    for (idx_t i = 0; i < k; i++) {
        seq_t den = (seq_t)(i + 1);
        seq_t g = gcd(result, den);
        seq_t d = den / g;
        result = (result / g) * ((seq_t)(r - i) / d);
    }
    return result;
}

static seq_t A001700_a(idx_t n) {
    seq_t result = 1;
    for (idx_t i = 1; i <= n; i++) {
        seq_t m = (seq_t)n + 1 + (seq_t)i;
        seq_t d = (seq_t)i;
        seq_t g = gcd(result, d);
        result = (result / g) * (m / (d / g));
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
    return A007318_a(r, k) * A001700_a(r - k);
}
