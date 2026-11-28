/*
 * A151581  Number of permutations of 1..n arranged in a circle with exactly 8
 *          adjacent element pairs in decreasing order.
 * https://oeis.org/A151581
 *
 * Offset:    8    (a(8) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n*A001244(n-1), where A001244(m) = Sum_{j=0..7}
 *            (-1)^j*binomial(m+1,j)*(8-j)^m for m >= 8 (0 for m < 8)
 * Range:     u8 n <= 9, u16 n <= 10, u32 n <= 13, u64 n <= 21, u128 n <= 41,
 *            big any n
 * Validated: full, pass, 493 terms through n = 500 (2026-11-26)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/ipow_idx.h"

static seq_t A001244_a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    int j;
    if (n < 8) return 0;
    for (j = 0; j <= 7; j++) {
        seq_t binom;
        seq_t term;
        int i;
        if (n <= 1000) {
            uint64_t b = 1;
            for (i = 0; i < j; i++)
                b = b * (uint64_t)(n + 1 - (idx_t)i) / (uint64_t)(i + 1);
            binom = (seq_t)b;
        } else {
            binom = 1;
            for (i = 0; i < j; i++)
                binom = binom * ((seq_t)n + 1 - i) / (i + 1);
        }
        term = binom * ipow_idx((seq_t)(8 - j), n);
        if (j & 1) neg += term;
        else pos += term;
    }
    return pos - neg;
}

seq_t a(idx_t n)
{
    if (n < 8) return 0;
    return (seq_t)n * A001244_a(n - 1);
}
