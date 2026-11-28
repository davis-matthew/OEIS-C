/*
 * A249183  a(n) = row n of triangle A249133, concatenated.
 * https://oeis.org/A249183
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2*n} A249133(n,k)*10^k, where A249133(n,k) = 1
 *            if k=2n; C(n,k/2) mod 2 if k even; C(n-1,(k-1)/2) mod 2 if k odd
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 4, u64 n <= 9, u128 n <= 19,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline int A249183_bit(idx_t r, idx_t pos)
{
    if (pos == 2 * r) return 1;
    idx_t i = pos >> 1;
    idx_t m = (pos & 1) ? (r - 1) : r;
    return ((i & (m - i)) == 0) ? 1 : 0;
}

seq_t a(idx_t n)
{
    seq_t res = 0;
    /* Horner from the top digit (k = 2n) down to k = 0 */
    for (idx_t j = 0; j <= 2 * n; j++) {
        idx_t k = 2 * n - j;
        res = res * 10 + (seq_t)A249183_bit(n, k);
    }
    return res;
}
