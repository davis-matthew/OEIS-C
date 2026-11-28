/*
 * A134308  A007318 * A082137.
 * https://oeis.org/A134308
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k), n = r*(r+1)/2 + k, T(r,k) = Sum_{j=k..r}
 *            C(r,j)*S(j,k), where S = A082137 triangle: S(0,0)=1,
 *            S(1,0)=S(1,1)=1, S(i,k) = 2*S(i-1,k) + 2*S(i-1,k-1) - S(i-2,k) -
 *            2*S(i-2,k-1)
 * Range:     u8 n <= 22, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    size_t W = (size_t)r + 1;

    seq_t *S = mem_new(seq_t, W * W);
    seq_t *C = mem_new(seq_t, W);
    S[0] = 1;
    for (size_t i = 1; i <= (size_t)r; i++) {
        for (size_t c = 0; c <= i; c++) {
            seq_t v;
            if (i == 1) {
                v = 1;
            } else {
                seq_t a1 = (c <= i - 1) ? S[(i - 1) * W + c] : 0;
                seq_t b1 = (c > 0) ? S[(i - 1) * W + c - 1] : 0;
                seq_t c1 = (c <= i - 2) ? S[(i - 2) * W + c] : 0;
                seq_t d1 = (c > 0 && c - 1 <= i - 2) ? S[(i - 2) * W + c - 1] : 0;
                v = 2 * a1 + 2 * b1 - c1 - 2 * d1;
            }
            S[i * W + c] = v;
        }
    }
    C[0] = 1;
    for (size_t j = 0; j < (size_t)r; j++)
        C[j + 1] = C[j] * (seq_t)((size_t)r - j) / (seq_t)(j + 1);

    seq_t res = 0;
    for (size_t j = (size_t)k; j <= (size_t)r; j++)
        res += C[j] * S[j * W + (size_t)k];

    mem_free(S);
    mem_free(C);
    return res;
}
