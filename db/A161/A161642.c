/*
 * A161642  Triangle (by rows): T(n,k) = A007318(n,k) / A003989(n+1,k+1).
 * https://oeis.org/A161642
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = binomial(n,k)/gcd(n-k+1,k+1), 0<=k<=n; a(m)=T(r,k),
 *            m=r(r+1)/2+k
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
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
        seq_t g = gcd(result, den);
        seq_t d = den / g;
        result = (result / g) * ((seq_t)(r - i) / d);
    }
    seq_t gg = gcd((seq_t)(r - k + 1), (seq_t)(k + 1));
    return result / gg;
}
