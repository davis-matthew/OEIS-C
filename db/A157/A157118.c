/*
 * A157118  Triangle T(n, k) = f(n, k) + f(n, n-k), where f(n, k) =
 *          A001263(n*k+1, n-k+1) if k <= n otherwise A001263(n*(n-k)+1, k+1)
 *          and T(1, k) = 1, read by rows.
 * https://oeis.org/A157118
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = f(r,k) + f(r,r-k) with f(r,k) = A001263(r*k+1,
 *            r-k+1), where n = r*(r+1)/2 + k, 0 <= k <= r; A001263(m,j) =
 *            C(m-1,j-1)*C(m,j-1)/j (0 if j<1 or j>m)
 * Range:     u8 n <= 11, u16 n <= 22, u32 n <= 47, u64 n <= 108,
 *            u128 n <= 258, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   binomial, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"

static seq_t A001263_nar(idx_t m, idx_t j) {
    seq_t b1, b2, kk, g;
    if (j < 1 || j > m) return 0;
    b1 = binomial(m - 1, j - 1);
    b2 = binomial(m, j - 1);
    kk = (seq_t)j;
    g = gcd(b1, kk);
    b1 = b1 / g;
    kk = kk / g;
    b2 = b2 / kk;
    return b1 * b2;
}

static seq_t A157118_f(idx_t r, idx_t k) {
    return A001263_nar(r * k + 1, r - k + 1);
}

seq_t a(idx_t n) {
    idx_t r = 0, k;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    k = n - r * (r + 1) / 2;
    return A157118_f(r, k) + A157118_f(r, r - k);
}
