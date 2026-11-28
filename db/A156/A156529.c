/*
 * A156529  Triangle, T(n, k) = A008517(n+1, k+1)*A008517(n+1, n-k+1), read by
 *          rows.
 * https://oeis.org/A156529
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = E(n+1,k+1)*E(n+1,n-k+1), where E = A008517 with
 *            E(1,1)=1, E(m,j) = j*E(m-1,j) + (2*m-j)*E(m-1,j-1)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 29, u64 n <= 69, u128 n <= 176,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t k = n - r * (r + 1) / 2;
    idx_t R = r + 1;

    seq_t *e = mem_new(seq_t, (size_t)R + 2);
    e[1] = (seq_t)1;
    for (idx_t row = 2; row <= R; ++row) {
        for (idx_t c = row; c >= 2; --c) {
            e[c] = (seq_t)c * e[c] + (seq_t)(2 * row - c) * e[c - 1];
        }
    }
    seq_t res = e[k + 1] * e[R - k];
    mem_free(e);
    return res;
}
