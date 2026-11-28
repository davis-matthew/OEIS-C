/*
 * A204268  Permanent of the n-th principal submatrix of A204267.
 * https://oeis.org/A204268
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix f(i,j) = (i+j+1) mod 3,
 *            1<=i,j<=n. Rows/columns fall in 3 classes mod 3 (sizes
 *            R0,R1,R2), so a(n) = Prod R_r! * Sum_{x0} Prod_c C(R_c, x_{-c})
 *            * 2^Y, with x1,x2 fixed by x0
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 33,
 *            big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A204268_binom(long long m, long long k)
{
    if (k < 0 || k > m) return (seq_t)0;
    if (k > m - k) k = m - k;
    seq_t r = 1;
    for (long long i = 0; i < k; i++) {
        r = r * (seq_t)(m - i) / (seq_t)(i + 1);
    }
    return r;
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long R[3];
    R[0] = N / 3;
    R[1] = (N + 2) / 3;
    R[2] = (N + 1) / 3;

    seq_t fac = 1;
    for (int r = 0; r < 3; r++)
        for (long long i = 2; i <= R[r]; i++) fac = fac * (seq_t)i;

    seq_t total = 0;
    for (long long x0 = 0; x0 <= R[0]; x0++) {
        long long x1 = x0 + R[1] - R[0];
        long long x2 = R[1] - R[0] + x0;
        x1 = x0 + R[1] - R[0];
        x2 = R[1] - R[0] + x0;
        /* C0 = x0 + R1 - x1 ; C1 = x2 + R0 - x0  (C_c = R_c) */
        x1 = x0 + R[1] - R[0];
        x2 = R[1] - R[0] + x0;
        if (x1 < 0 || x1 > R[1] || x2 < 0 || x2 > R[2]) continue;
        long long Y = (R[0] - x0) + (R[1] - x1) + (R[2] - x2);
        seq_t t = A204268_binom(R[0], x0) * A204268_binom(R[1], x2)
                * A204268_binom(R[2], x1);
        for (long long i = 0; i < Y; i++) t = t * 2;
        total += t;
    }
    return total * fac;
}
