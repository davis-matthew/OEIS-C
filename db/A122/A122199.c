/*
 * A122199  Permutation of natural numbers: a recursed variant of A122155.
 * https://oeis.org/A122199
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; for n>0, a(n) = A053644(A122155(n)) +
 *            a(A053645(A122155(n))), computed iteratively
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t result = 0;
    while (n != 0) {
        /* m = A122155(n) */
        idx_t k = 0;
        idx_t t = n;
        while (t >>= 1) ++k;
        idx_t p = (idx_t)1 << k;
        idx_t m;
        if (n == p) {
            m = n;
        } else {
            /* 2^(k+1) - (n-p); unsigned wraparound is exact since result < 2^64 */
            m = (p << 1) - (n - p);
        }
        /* A053644(m) and A053645(m) */
        idx_t kk = 0;
        t = m;
        while (t >>= 1) ++kk;
        idx_t q = (idx_t)1 << kk;
        result += (seq_t)q;
        n = m - q;
    }
    return result;
}
