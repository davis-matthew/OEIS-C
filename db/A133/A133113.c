/*
 * A133113  A128174 * A007318 * A133080.
 * https://oeis.org/A133113
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i<=n, i==n (mod 2)} ( C(i-1,k-1) + [k
 *            odd]*C(i-1,k) ), i.e. A128174 * A007318 * A133080 as lower
 *            triangular matrices; a(n) is read by rows
 * Range:     u8 n <= 49, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A133113_binom(idx_t n, idx_t k) {
    if (k > n) return (seq_t)0;
    return binomial(n, k);
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    /* find row r with r(r+1)/2 >= n */
    idx_t r = 1;
    idx_t prev = 0; /* r(r-1)/2 */
    while (prev + r < n) {
        prev += r;
        r++;
    }
    idx_t m = n - prev; /* column, 1-based */

    seq_t total = 0;
    idx_t i = r;
    while (i >= m) {
        seq_t q = A133113_binom(i - 1, m - 1);
        if (m & 1) q += A133113_binom(i - 1, m);
        total += q;
        if (i < 2) break;
        i -= 2;
    }
    return total;
}
