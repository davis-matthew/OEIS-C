/*
 * A144462  A triangle sequence designed as a step function around the
 *          determinants: a(n)=A000045(n); t(n,m)=If[m == 0 || m == 1, 2 - m,
 *          If[ m < n, Ceiling[(a(m) - 1)/a(n) + 1], a(n) + 1]].
 * https://oeis.org/A144462
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, uned
 * Formula:   flattened triangle, row k (k>=1) has entries m=0..k-1 with
 *            N=k-1; t(N,m)=2-m for m<=1, else 1+ceil((F(m)-1)/F(N)) if m<N,
 *            else F(N)+1, F=A000045
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A000045_a(idx_t n)
{
    seq_t x = 0, y = 1;
    idx_t i;
    for (i = 0; i < n; i++) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t p = n - 1;
    idx_t k = 1;
    while (p >= k) {
        p -= k;
        k++;
    }
    idx_t N = k - 1;
    idx_t m = p;
    if (m == 0) return 2;
    if (m == 1) return 1;
    seq_t fN = A000045_a(N);
    if (m < N) {
        seq_t x = A000045_a(m) - 1;
        return (seq_t)1 + (x + fN - 1) / fN;
    }
    return fN + 1;
}
