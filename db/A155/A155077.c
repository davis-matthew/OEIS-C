/*
 * A155077  Matrix inverse of A155076.
 * https://oeis.org/A155077
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   inverse of lower-triangular unit matrix M = A155076; T(r,r)=1,
 *            T(r,j)=Sum_{k=j..floor(r/2)} T(k,j) for j<r
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n) r++;
    idx_t j = n - ((r - 1) * r) / 2;

    /* column j of the inverse, rows j..r */
    seq_t *c = mem_new(seq_t, (size_t)(r + 1));
    c[j] = (seq_t)1;
    for (idx_t m = j + 1; m <= r; m++) {
        seq_t s = (seq_t)0;
        for (idx_t k = j; k <= m / 2; k++) s += c[k];
        c[m] = s;
    }
    seq_t res = c[r];
    mem_free(c);
    return res;
}
