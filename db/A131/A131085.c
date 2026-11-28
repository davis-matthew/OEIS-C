/*
 * A131085  Triangle T(n,k) (n>=0, 0<=k<=n-1) read by rows, A007318 * A129686.
 * https://oeis.org/A131085
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = T(n-1,k-1) + T(n-1,k) for 1 <= k <= n, with T(n,0) = 1
 *            - n*(n-1)/2 and T(0,0) = 1; a(m) = T(r,k), m = r*(r+1)/2 + k, 0
 *            <= k <= r
 * Range:     i8 n <= 56, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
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
        r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *row = mem_new(seq_t, r + 2);
    row[0] = 1;
    for (idx_t i = 1; i <= r; i++) {
        for (idx_t j = i; j >= 1; j--)
            row[j] = row[j] + row[j - 1];
        row[0] = (seq_t)1 - (seq_t)i * ((seq_t)i - 1) / 2;
    }
    seq_t res = row[k];
    mem_free(row);
    return res;
}
