/*
 * A171700  Triangle T : T(n,k)= A007318(n,k)*a(n-k) with a(0)=0 and a(n)=
 *          A077957(n-1) for n>0.
 * https://oeis.org/A171700
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n,k)*b(n-k), b(0)=0, b(m)=A077957(m-1) for m>0
 *            (A077957(j) = 2^(j/2) for even j, else 0); a(r*(r+1)/2+k) =
 *            T(r,k)
 * Range:     u8 n <= 46, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   gcd, isqrt_u64, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/isqrt_u64.h"
#include "../utils/pow2.h"

static seq_t A171700_binom(idx_t r, idx_t k) {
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
    return result;
}

seq_t a(idx_t n) {
    idx_t r = (isqrt_u64(1 + 8 * n) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    while (r > 0 && r * (r + 1) / 2 > n)
        r--;
    idx_t k = n - r * (r + 1) / 2;
    idx_t m = r - k;
    if (m == 0 || ((m - 1) & 1))
        return (seq_t)0;
    return A171700_binom(r, k) * pow2((m - 1) >> 1);
}
