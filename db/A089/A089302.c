/*
 * A089302  Triangle read by rows in which each row is the inverse binomial
 *          transform of a diagonal of A089246.
 * https://oeis.org/A089302
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = c(R,i), n = R(R-1)/2 + i + 1, 0 <= i < R, where c(R,i) =
 *            Sum_{j=0..i} (-1)^(i-j)*C(i,j)*d_R(j) is the inverse binomial
 *            transform of the diagonal d_R(j) = A089246(R+j, j) (triangle
 *            T(r,k), r-k = R, R >= 2); row R=1 is the single term 1
 * Range:     u8 n <= 14, u16 n <= 44, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/ipow_idx.h"

/* T(r,k) of A089246 */
static seq_t A089246_T(idx_t r, idx_t k)
{
    seq_t result = (k == r) ? 1 : 0;
    if (r > k) {
        seq_t binom = 1;
        for (idx_t m = k; m <= r - 1; ++m) {
            idx_t e = m - k;
            seq_t p1 = ipow_idx((seq_t)(r - m), e);
            seq_t p2 = ipow_idx((seq_t)(r - 1 - m), e);
            seq_t diff = p1 - p2;
            result += binom * diff;
            seq_t numer = binom * (seq_t)(m + 1);
            seq_t denom = (seq_t)(m + 1 - k);
            binom = numer / denom;
        }
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t R = 1;
    idx_t rem = n;
    while (rem > R) {
        rem -= R;
        R++;
    }
    idx_t i = rem - 1;
    if (R == 1) return 1;

    seq_t pos = 0, neg = 0;
    seq_t C = 1; /* C(i,j) */
    for (idx_t j = 0; j <= i; ++j) {
        seq_t d = A089246_T(R + j, j);
        seq_t term = C * d;
        if (((i - j) & 1) != 0) neg += term;
        else pos += term;
        C = C * (seq_t)(i - j) / (seq_t)(j + 1);
    }
    return pos - neg;
}
