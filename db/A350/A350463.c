/*
 * A350463  Table read by rows, T(n, k) = Y(2*n, k, Z(2*n - k)) where Y are
 *          the partial Bell polynomials and Z(m) is the list [A126869(j),
 *          j=-1..2*m].
 * https://oeis.org/A350463
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Y(2n,k, x_1,x_2,...) with x_i = A126869(i-2) (x_1 = 0),
 *            i.e. x_i = binomial(i-2,(i-2)/2) for even i >= 2, else 0.
 *            Partial Bell polynomials via B(m,j) = Sum_{i=1..m-j+1}
 *            binomial(m-1,i-1)*x_i*B(m-i,j-1), B(0,0) = 1
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

static seq_t A350463_x(idx_t i)
{
    if (i < 2 || (i & 1))
        return 0;
    return binomial(i - 2, (i - 2) / 2);
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t N = 2 * r;
    idx_t W = k + 1;

    seq_t *xs = mem_new(seq_t, N + 2);
    for (idx_t i = 0; i <= N; i++)
        xs[i] = A350463_x(i);

    seq_t *B = mem_new(seq_t, (N + 1) * W);
    B[0] = 1;
    for (idx_t m = 1; m <= N; m++) {
        for (idx_t j = 1; j <= k && j <= m; j++) {
            seq_t s = 0;
            for (idx_t i = 2; i <= m - j + 1; i += 2) {
                s += binomial(m - 1, i - 1) * xs[i] * B[(m - i) * W + (j - 1)];
            }
            B[m * W + j] = s;
        }
    }
    seq_t res = B[N * W + k];
    mem_free(B);
    mem_free(xs);
    return res;
}
