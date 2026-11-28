/*
 * A131257  Triangle read by rows: A052509 * A097807 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A131257
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   a(n) = Sum_{j=k..r} (-1)^(j-k) * T(r,j), where row r and column
 *            k are given by n = r(r+1)/2 + k, and T(r,j) = Sum_{i=0..j}
 *            C(r-j,i) (this is A052509); this is the product with A097807
 * Range:     i8 n <= 90, i16 n <= 90, i32 n <= 90, i64 n <= 90, i128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A131257_T(uint64_t r, uint64_t j) {
    uint64_t m = r - j;
    uint64_t lim = (m < j) ? m : j;
    seq_t c = 1;
    seq_t s = 0;
    for (uint64_t i = 0; i <= lim; i++) {
        s += c;
        if (i < lim) {
            c = c * (seq_t)(m - i) / (seq_t)(i + 1);
        }
    }
    return s;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t k = N - r * (r + 1) / 2;
    seq_t total = 0;
    for (uint64_t j = k; j <= r; j++) {
        seq_t t = A131257_T(r, j);
        if ((j - k) & 1) total -= t;
        else total += t;
    }
    return total;
}
