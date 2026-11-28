/*
 * A108076  Triangle in A071946 with rows reversed.
 * https://oeis.org/A108076
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = A071946(n,n-k), with A071946: T(0,0)=1, T(n,k) =
 *            T(n,k-1) + T(n-1,k) + T(n-3,k-1), T(n,k)=0 for k<0 or k>n; a(n)
 *            is the triangle read by rows
 * Range:     u8 n <= 27, u16 n <= 65, u32 n <= 189, u64 n <= 594,
 *            u128 n <= 2144, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n)
        ++r;
    idx_t k = n - (r * (r + 1)) / 2;
    idx_t w = r + 1;

    seq_t *T = mem_new(seq_t, (size_t)(w * w));
    for (idx_t i = 0; i <= r; ++i) {
        for (idx_t j = 0; j <= i; ++j) {
            seq_t v = 0;
            if (i == 0 && j == 0) {
                v = 1;
            } else {
                if (j > 0) v += T[i * w + j - 1];
                if (i > 0 && j <= i - 1) v += T[(i - 1) * w + j];
                if (i >= 3 && j > 0 && j - 1 <= i - 3) v += T[(i - 3) * w + j - 1];
            }
            T[i * w + j] = v;
        }
    }
    seq_t res = T[r * w + (r - k)];
    mem_free(T);
    return res;
}
