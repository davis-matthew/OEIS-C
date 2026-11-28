/*
 * A155033  Matrix inverse of A155031.
 * https://oeis.org/A155033
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   inverse of lower-triangular A155031 matrix M (M(n,n)=1, M(n,k)=0
 *            if k|n, else -1); T(n,n)=1, T(n,k) = Sum_{j=k..n-1, j does not
 *            divide n} T(j,k) for k<n
 * Range:     u8 n <= 67, u16 n <= 191, u32 n <= 631, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - (r - 1) * r / 2;
    idx_t w = r + 1;
    seq_t *T = mem_new(seq_t, w * w);
    for (idx_t i = 1; i <= r; i++) {
        T[i * w + i] = 1;
        for (idx_t c = 1; c < i; c++) {
            seq_t s = 0;
            for (idx_t j = c; j < i; j++) {
                if (i % j != 0) s += T[j * w + c];
            }
            T[i * w + c] = s;
        }
    }
    seq_t res = T[r * w + k];
    mem_free(T);
    return res;
}
