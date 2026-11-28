/*
 * A265608  Triangle read by rows: Bell transform of A000262.
 * https://oeis.org/A265608
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=1..n-k+1} binomial(n-1,i-1)*x(i)*T(n-i,k-1),
 *            T(0,0)=1, T(n,0)=0 for n>0, where x(i) = A000262(i-1),
 *            A000262(m) = (2m-1)*A000262(m-1) - (m-1)*(m-2)*A000262(m-2),
 *            A000262(0)=A000262(1)=1; a(n) is read by rows
 * Range:     u8 n <= 21, u16 n <= 45, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long r = 0, k, W, i, m, j, t;
    seq_t *x, *C, *B, res;

    while ((idx_t)(r + 1) * (idx_t)(r + 2) / 2 <= n)
        r++;
    k = (long long)(n - (idx_t)r * (idx_t)(r + 1) / 2);
    W = r + 1;

    x = mem_new(seq_t, W + 1);
    C = mem_new(seq_t, W * W);
    B = mem_new(seq_t, W * W);

    /* x[i] = A000262(i-1) */
    {
        seq_t prev = 1, cur = 1;
        for (i = 1; i <= r; i++) {
            long long q = i - 1;
            if (q < 2) {
                x[i] = 1;
            } else {
                seq_t nx = (seq_t)(2 * q - 1) * cur - (seq_t)((q - 1) * (q - 2)) * prev;
                prev = cur;
                cur = nx;
                x[i] = cur;
            }
        }
    }

    /* Pascal triangle */
    for (m = 0; m < W; m++) {
        C[m * W + 0] = 1;
        for (j = 1; j <= m; j++) {
            seq_t v = C[(m - 1) * W + (j - 1)];
            if (j <= m - 1)
                v += C[(m - 1) * W + j];
            C[m * W + j] = v;
        }
    }

    B[0] = 1;
    for (m = 1; m <= r; m++) {
        for (j = 1; j <= m; j++) {
            seq_t s = 0;
            for (i = 1; i <= m - j + 1; i++) {
                s += C[(m - 1) * W + (i - 1)] * x[i] * B[(m - i) * W + (j - 1)];
            }
            B[m * W + j] = s;
        }
    }
    t = r * W + k;
    res = B[t];

    mem_free(x);
    mem_free(C);
    mem_free(B);
    return res;
}
