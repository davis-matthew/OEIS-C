/*
 * A105628  Row sums of triangle A105626.
 * https://oeis.org/A105628
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A105626(n,k), where A105626 = T^(3/2), T =
 *            A105615 (lower unit-triangular); computed by S = sqrt(T) via
 *            S(n,k) = (T(n,k) - Sum_{j=k+1..n-1} S(n,j)*S(j,k))/2, S(n,n)=1,
 *            then T*S. T(n,n)=1, T(n,k) = 2(k+1)T(n,k+1) + Sum_{j=1..n-k-1}
 *            T(j,0)*T(n,j+k+1)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 15, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n + 1;
    seq_t *T = mem_new(seq_t, m * m);
    seq_t *S = mem_new(seq_t, m * m);
    idx_t r, k, j;

    for (r = 0; r < m; ++r) {
        T[r * m + r] = 1;
        for (k = r; k-- > 0;) {
            seq_t sum = 0;
            for (j = 1; j + k + 1 <= r; ++j)
                sum += T[j * m + 0] * T[r * m + j + k + 1];
            T[r * m + k] = (seq_t)(2 * (k + 1)) * T[r * m + k + 1] + sum;
        }
    }

    for (r = 0; r < m; ++r) {
        S[r * m + r] = 1;
        for (k = r; k-- > 0;) {
            seq_t sum = 0;
            for (j = k + 1; j < r; ++j)
                sum += S[r * m + j] * S[j * m + k];
            S[r * m + k] = (T[r * m + k] - sum) / 2;
        }
    }

    seq_t total = 0;
    for (k = 0; k <= n; ++k) {
        seq_t u = 0;
        for (j = k; j <= n; ++j)
            u += T[n * m + j] * S[j * m + k];
        total += u;
    }

    mem_free(T);
    mem_free(S);
    return total;
}
