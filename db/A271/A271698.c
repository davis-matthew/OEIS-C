/*
 * A271698  Triangle read by rows, T(n,k) = Sum_{j=0..n} C(-j,-n)*E1(j,k), E1
 *          the Eulerian numbers A173018, for n>=0 and 0<=k<=n.
 * https://oeis.org/A271698
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=1..n} (-1)^(n-j)*C(n-1,j-1)*E1(j,k) for n>=1,
 *            T(0,0)=1; E1(j,k)=(k+1)*E1(j-1,k)+(j-k)*E1(j-1,k-1), E1(j,0)=1,
 *            E1(j,j)=0
 * Range:     u8 n <= 30, u16 n <= 58, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t N = 0;
    while ((N + 1) * (N + 2) / 2 <= n) ++N;
    idx_t K = n - N * (N + 1) / 2;
    if (N == 0) return (seq_t)1;

    seq_t *E = mem_new(seq_t, N + 2);   /* Eulerian row, updated in place */
    seq_t *B = mem_new(seq_t, N + 1);   /* Pascal row C(N-1, .) */
    E[0] = (seq_t)1;

    B[0] = (seq_t)1;
    for (idx_t i = 1; i + 1 <= N; ++i) {
        for (idx_t m = i; m >= 1; --m)
            B[m] = B[m] + B[m - 1];
    }

    seq_t pos = 0, neg = 0;
    for (idx_t j = 1; j <= N; ++j) {
        for (idx_t k = j; k >= 1; --k)
            E[k] = (seq_t)(k + 1) * E[k] + (seq_t)(j - k) * E[k - 1];
        E[0] = (seq_t)1;
        seq_t term = B[j - 1] * E[K];
        if (((N - j) & 1) == 0) pos += term;
        else neg += term;
    }
    seq_t res = pos - neg;
    mem_free(E);
    mem_free(B);
    return res;
}
