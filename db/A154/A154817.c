/*
 * A154817  Triangle T(n,k) = A060187(n+2,k+2), 1<=k<=n.
 * https://oeis.org/A154817
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A060187(r+2, k+1) where n = r*(r-1)/2 + k, 1<=k<=r;
 *            A060187(i,j) = (2i-2j+1)*A060187(i-1,j-1) +
 *            (2j-1)*A060187(i-1,j), A060187(1,1) = 1 (zero outside 1<=j<=i)
 * Range:     u8 n <= 7, u16 n <= 17, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t r = 1;
    while ((unsigned __int128)r * (r + 1) / 2 < n) ++r;
    idx_t k = n - (idx_t)((unsigned __int128)r * (r - 1) / 2);
    idx_t R = r + 2, c = k + 1;

    seq_t *row = mem_new(seq_t, R + 2);
    row[1] = 1;
    for (idx_t i = 2; i <= R; ++i) {
        for (idx_t j = i; j >= 1; --j) {
            seq_t left = row[j - 1];
            seq_t up = (j < i) ? row[j] : (seq_t)0;
            row[j] = (seq_t)(2 * i - 2 * j + 1) * left + (seq_t)(2 * j - 1) * up;
        }
    }
    seq_t res = row[c];
    mem_free(row);
    return res;
}
