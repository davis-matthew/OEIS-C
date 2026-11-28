/*
 * A136534  A001263 * A128064 (unsigned).
 * https://oeis.org/A136534
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = k*(N(r,k) + N(r,k+1)), N(r,k) =
 *            C(r-1,k-1)*C(r,k-1)/k (Narayana, N(r,r+1)=0), row r, 1 <= k <=
 *            r, n = r*(r-1)/2 + k
 * Range:     u8 n <= 17, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"

static seq_t A136534_nar(idx_t r, idx_t k) {
    seq_t b1, b2, kk, g;
    if (k < 1 || k > r) return 0;
    b1 = binomial(r - 1, k - 1);
    b2 = binomial(r, k - 1);
    kk = (seq_t)k;
    g = gcd(b1, kk);
    b1 = b1 / g;
    kk = kk / g;
    b2 = b2 / kk;
    return b1 * b2;
}

seq_t a(idx_t n) {
    idx_t r = 1;
    idx_t k;
    while (n > r) {
        n -= r;
        r++;
    }
    k = n;
    return (seq_t)k * (A136534_nar(r, k) + A136534_nar(r, k + 1));
}
