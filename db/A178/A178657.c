/*
 * A178657  Irregular triangle: the coefficient [x^k] of the polynomial
 *          (1-x)^(2*n-1) * Sum_{s>=0} A001263(n+2*s,2*s+1)*x^s in row n >= 1
 *          and column k >= 0.
 * https://oeis.org/A178657
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = [x^k] (1-x)^(2*r-1) * Sum_{s>=0}
 *            A001263(r+2*s,2*s+1)*x^s, where row r has floor((3r-1)/2)
 *            entries (k=0..floor(3(r-1)/2)) and n indexes the triangle read
 *            by rows
 * Range:     u8 n <= 11, u16 n <= 30, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   binomial, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"

/* Narayana number N(m,j) = C(m-1,j-1)*C(m,j-1)/j */
static seq_t A178657_narayana(idx_t m, idx_t j) {
    seq_t b1 = binomial(m - 1, j - 1);
    seq_t b2 = binomial(m, j - 1);
    seq_t kk = (seq_t)j;
    seq_t g = gcd(b1, kk);
    b1 = b1 / g;
    kk = kk / g;
    b2 = b2 / kk;
    return b1 * b2;
}

seq_t a(idx_t n) {
    idx_t r = 1;
    idx_t i = n;
    for (;;) {
        idx_t len = (3 * r - 1) / 2;
        if (i <= len) break;
        i -= len;
        r++;
    }
    idx_t k = i - 1;
    seq_t pos = 0, neg = 0;
    for (idx_t s = 0; s <= k; s++) {
        seq_t t = A178657_narayana(r + 2 * s, 2 * s + 1) * binomial(2 * r - 1, k - s);
        if (((k - s) & 1) == 0) pos += t;
        else neg += t;
    }
    return pos - neg;
}
