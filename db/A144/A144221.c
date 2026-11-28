/*
 * A144221  Triangle read by rows, A118433 * A007318^(-1) * A000012.
 * https://oeis.org/A144221
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T = A118433 * A007318^(-1) * A000012 (lower triangular, read by
 *            rows). With H(r,i) = C(r,i)*(-1)^(floor((r+1)/2)-floor(i/2)+r-i)
 *            (A118433): T(r,0) = H(r,0); T(r,j) = Sum_{i=j..r}
 *            H(r,i)*(-1)^(i-j)*C(i-1,j-1) for j>=1. The listed data is the
 *            flattened triangle with its second entry omitted, so a(0...
 * Range:     i8 n <= 35, i16 n <= 53, i32 n <= 53, i64 n <= 53, i128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A144221_binom(idx_t N, idx_t K)
{
    if (K > N) return 0;
    if (K > N - K) K = N - K;
    seq_t res = 1;
    for (idx_t i = 1; i <= K; i++) {
        res = res * (seq_t)(N - K + i);
        res = res / (seq_t)i;
    }
    return res;
}

static seq_t A144221_H(idx_t r, idx_t i)
{
    seq_t c = A144221_binom(r, i);
    idx_t e = ((r + 1) >> 1) + r + (i >> 1) + i;
    if (e & 1) c = -c;
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    idx_t m = n + 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m) r++;
    idx_t j = m - r * (r + 1) / 2;

    if (j == 0) return A144221_H(r, 0);

    seq_t sum = 0;
    for (idx_t i = j; i <= r; i++) {
        seq_t term = A144221_H(r, i) * A144221_binom(i - 1, j - 1);
        if ((i - j) & 1) sum -= term;
        else sum += term;
    }
    return sum;
}
