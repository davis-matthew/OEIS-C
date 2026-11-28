/*
 * A100279  a(n) = A100107(A000032(n)).
 * https://oeis.org/A100279
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, changed
 * Formula:   a(n) = Sum_{d | L(n)} L(d), where L = A000032 (Lucas numbers,
 *            L(0)=2, L(1)=1, L(k)=L(k-1)+L(k-2))
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 7, u64 n <= 9, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* N = Lucas(n) as an index */
    idx_t N;
    {
        idx_t x = 2, y = 1, t, i;
        if (n == 0) N = 2;
        else {
            for (i = 1; i < n; i++) { t = x + y; x = y; y = t; }
            N = y;
        }
    }
    /* Single pass over Lucas numbers L(k), k=1..N, summing those with k | N */
    seq_t p = 2, q = 1; /* L(k-1), L(k) with k=1 */
    seq_t sum = 0;
    for (idx_t k = 1; k <= N; k++) {
        if (N % k == 0) sum += q;
        seq_t t = p + q;
        p = q;
        q = t;
    }
    return sum;
}
