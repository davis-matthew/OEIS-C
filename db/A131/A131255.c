/*
 * A131255  A004070 * A000012(signed).
 * https://oeis.org/A131255
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = Sum_{j=c..r} (-1)^(j-c) * W(r-j,j), where W(n,k) =
 *            Sum_{i=0..n} binomial(k,i) (A004070 as a lower-triangular
 *            matrix, times the signed all-ones triangle); a(n) = T(r,c) with
 *            n = r(r+1)/2 + c
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A131255_w(idx_t n, idx_t k) {
    idx_t top = n < k ? n : k;
    seq_t s = 0;
    for (idx_t i = 0; i <= top; i++) s += binomial(k, i);
    return s;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t c = n - r * (r + 1) / 2;

    seq_t pos = 0, neg = 0;
    for (idx_t j = c; j <= r; j++) {
        seq_t t = A131255_w(r - j, j);
        if (((j - c) & 1) == 0) pos += t;
        else neg += t;
    }
    return pos - neg;
}
