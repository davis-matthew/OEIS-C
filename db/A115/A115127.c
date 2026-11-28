/*
 * A115127  Second (k=2) triangle of numbers related to totally asymmetric
 *          exclusion process (case alpha=1, beta=1).
 * https://oeis.org/A115127
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   a(n,m) = Sum_{k=m..n} A115126(k,m), with A115126(k,m) =
 *            binomial(k+m,m)*(k-m+1)/(k+1); the triangle is read by rows, row
 *            n (n>=2) holding m=1..n-1
 * Range:     u8 n <= 13, u16 n <= 43, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 53 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A115126_tri(idx_t k, idx_t m) {
    seq_t v = binomial(k + m, m);
    v *= (seq_t)(k - m + 1);
    v /= (seq_t)(k + 1);
    return v;
}

seq_t a(idx_t N) {
    idx_t t = N - 2;
    idx_t r = 1;
    while (r * (r + 1) / 2 <= t) r++;
    idx_t j = t - r * (r - 1) / 2 + 1;   /* column m, 1..r */
    idx_t n = r + 1;
    seq_t s = 0;
    for (idx_t k = j; k <= n; k++) s += A115126_tri(k, j);
    return s;
}
