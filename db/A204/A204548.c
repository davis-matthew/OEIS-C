/*
 * A204548  Permanent of the n-th principal submatrix of A204547.
 * https://oeis.org/A204548
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = 1 if (i+j) mod 4
 *            is 0 or 1, else 0 (A204547 principal submatrix). Computed by
 *            grouping rows/columns by residue mod 4 and summing over
 *            block-count tables: sum of prod C(R_r,x_r) * prod C(C_c,a_c) *
 *            prod k!
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 17, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A204548_binom(long long m, long long k)
{
    if (k < 0 || k > m) return (seq_t)0;
    seq_t res = 1;
    long long i;
    for (i = 0; i < k; i++) {
        res = res * (seq_t)(m - i) / (seq_t)(i + 1);
    }
    return res;
}

static seq_t A204548_fact(long long k)
{
    seq_t r = 1;
    long long i;
    for (i = 2; i <= k; i++) r *= (seq_t)i;
    return r;
}

seq_t a(idx_t n)
{
    long long R[4];
    long long r, x0, x1, x2, x3;
    long long N = (long long)n;
    for (r = 0; r < 4; r++) {
        /* count of i in 1..N with i mod 4 == r */
        R[r] = (r == 0) ? N / 4 : (N - r >= 0 ? (N - r) / 4 + 1 : 0);
    }
    seq_t total = 0;
    for (x0 = 0; x0 <= R[0]; x0++) {
        for (x1 = 0; x1 <= R[1]; x1++) {
            /* column class 0 gets x0 from r0 and R1-x1 from r1 */
            long long c0a = x0, c0b = R[1] - x1;
            if (c0a + c0b != R[0]) continue;
            for (x2 = 0; x2 <= R[2]; x2++) {
                /* column class 3 gets x1 from r1 and R2-x2 from r2 */
                long long c3a = x1, c3b = R[2] - x2;
                if (c3a + c3b != R[3]) continue;
                for (x3 = 0; x3 <= R[3]; x3++) {
                    /* column class 1: R0-x0 from r0, x3 from r3 */
                    long long c1a = R[0] - x0, c1b = x3;
                    /* column class 2: x2 from r2, R3-x3 from r3 */
                    long long c2a = x2, c2b = R[3] - x3;
                    if (c1a + c1b != R[1]) continue;
                    if (c2a + c2b != R[2]) continue;
                    seq_t t = A204548_binom(R[0], x0);
                    t *= A204548_binom(R[1], x1);
                    t *= A204548_binom(R[2], x2);
                    t *= A204548_binom(R[3], x3);
                    t *= A204548_binom(R[0], c0a);
                    t *= A204548_binom(R[1], c1a);
                    t *= A204548_binom(R[2], c2a);
                    t *= A204548_binom(R[3], c3a);
                    t *= A204548_fact(c0a) * A204548_fact(c0b);
                    t *= A204548_fact(c1a) * A204548_fact(c1b);
                    t *= A204548_fact(c2a) * A204548_fact(c2b);
                    t *= A204548_fact(c3a) * A204548_fact(c3b);
                    total += t;
                }
            }
        }
    }
    return total;
}
