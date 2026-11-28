/*
 * A227928  Powers of 2 or of 3 in order as occurring in the two ways of
 *          parenthesizing the terms in A006895.
 * https://oeis.org/A227928
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n >= 2, a(n) lists the terms 2^(j-1) (j >= 2) and
 *            3^(k-1) (k >= 2) in the order of their cumulative sums 2^j - 1
 *            and (3^k - 1)/2, with 2^j - 1 < (3^k - 1)/2 iff j < k*log2(3).
 *            Computed by merging
 * Range:     u8 n <= 13, u16 n <= 26, u32 n <= 52, u64 n <= 104,
 *            u128 n <= 208, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    const double L3 = 1.5849625007211561814537389;
    idx_t j = 2, k = 2;
    seq_t p2 = (seq_t)2, p3 = (seq_t)3;
    seq_t cur = (seq_t)1;
    for (idx_t i = 2; i <= n; i++) {
        if ((double)(j + 1) < (double)k * L3) {
            cur = p2;
            p2 = p2 * 2;
            j++;
        } else {
            cur = p3;
            p3 = p3 * 3;
            k++;
        }
    }
    return cur;
}
