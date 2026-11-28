/*
 * A143778  Eigentriangle of A001263: T(n,k) = A001263(n+1,k+1)*A102812(k).
 * https://oeis.org/A143778
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = A001263(r+1,k+1)*E(k), with n = r(r+1)/2 + k,
 *            0<=k<=r, where A001263(m,j) = C(m-1,j-1)*C(m,j-1)/j and E =
 *            A102812: E(0)=1, E(m) = Sum_{j=1..m} A001263(m,j)*E(j-1)
 * Range:     u8 n <= 17, u16 n <= 40, u32 n <= 85, u64 n <= 203,
 *            u128 n <= 489, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   binomial, gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t narayana_tri(idx_t r, idx_t k) {
    seq_t b1 = binomial(r - 1, k - 1);
    seq_t b2 = binomial(r, k - 1);
    seq_t kk = (seq_t)k;
    seq_t g = gcd(b1, kk);
    b1 = b1 / g;
    kk = kk / g;
    b2 = b2 / kk;
    return b1 * b2;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *E = mem_new(seq_t, r + 2);
    E[0] = 1;
    for (idx_t m = 1; m <= r; m++) {
        seq_t s = 0;
        for (idx_t j = 1; j <= m; j++) {
            s += narayana_tri(m, j) * E[j - 1];
        }
        E[m] = s;
    }
    seq_t res = narayana_tri(r + 1, k + 1) * E[k];
    mem_free(E);
    return res;
}
