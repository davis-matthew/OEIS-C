/*
 * A105624  Column 2 of triangle A105623.
 * https://oeis.org/A105624
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = S(n+2,2), where S = sqrt(T) is the unit lower-triangular
 *            matrix square root of T = A105615 (S*S = T), computed by S(i,k)
 *            = (T(i,k) - sum_{j=k+1}^{i-1} S(i,j)*S(j,k))/2, S(i,i)=1. T:
 *            T(r,r)=1, T(r,k)=2(k+1)T(r,k+1)+sum_{j=1}^{r-k-1}
 *            T(j,0)T(r,j+k+1)
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 8, u64 n <= 15, u128 n <= 17,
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
    idx_t R = n + 3;
    seq_t *T = mem_new(seq_t, R * R);
    seq_t *S = mem_new(seq_t, R * R);

    for (idx_t r = 0; r < R; ++r) {
        T[r * R + r] = 1;
        for (idx_t kk = r; kk-- > 0; ) {
            seq_t sum = 0;
            idx_t maxj = r - kk - 1;
            for (idx_t j = 1; j <= maxj; ++j)
                sum += T[j * R + 0] * T[r * R + j + kk + 1];
            T[r * R + kk] = T[r * R + kk + 1] * (seq_t)(2 * (kk + 1)) + sum;
        }
    }

    for (idx_t i = 2; i < R; ++i) {
        S[i * R + i] = 1;
        for (idx_t k = i; k-- > 2; ) {
            seq_t s = T[i * R + k];
            for (idx_t j = k + 1; j < i; ++j)
                s -= S[i * R + j] * S[j * R + k];
            S[i * R + k] = s / 2;
        }
    }

    seq_t res = S[(n + 2) * R + 2];
    mem_free(T);
    mem_free(S);
    return res;
}
