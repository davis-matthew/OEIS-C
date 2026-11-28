/*
 * A362379  Convolution triangle of A052547(n).
 * https://oeis.org/A362379
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(n,k) = T(n-1,k) + T(n-1,k-1) + 2*T(n-2,k) - T(n-2,k-1) -
 *            T(n-3,k); T(0,0)=T(1,1)=T(2,2)=1, T(1,0)=T(2,1)=0, T(2,0)=2;
 *            triangle read by rows, a(m) = T(r,k) with m = r(r+1)/2 + k
 * Range:     u8 n <= 55, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1 <= n) { start += r + 1; ++r; }
    idx_t k = n - start;

    idx_t w = r + 1;
    seq_t *T = mem_new(seq_t, (size_t)(w * w));
    if (!T) abort();

    for (idx_t i = 0; i <= r; ++i) {
        for (idx_t j = 0; j <= i; ++j) {
            seq_t v;
            if (i == 0) v = (seq_t)(j == 0 ? 1 : 0);
            else if (i == 1) v = (seq_t)(j == 1 ? 1 : 0);
            else if (i == 2) v = (seq_t)(j == 0 ? 2 : (j == 2 ? 1 : 0));
            else {
                v = (seq_t)0;
                if (j <= i - 1) v += T[(i - 1) * w + j];
                if (j >= 1) v += T[(i - 1) * w + (j - 1)];
                if (j <= i - 2) v += (seq_t)2 * T[(i - 2) * w + j];
                if (j >= 1 && j - 1 <= i - 2) v -= T[(i - 2) * w + (j - 1)];
                if (j <= i - 3) v -= T[(i - 3) * w + j];
            }
            T[i * w + j] = v;
        }
    }
    seq_t res = T[r * w + k];
    mem_free(T);
    return res;
}
