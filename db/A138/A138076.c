/*
 * A138076  Triangle read by rows: T(n, k) = (-1)^(n+k) * A060187(n+1, k+1).
 * https://oeis.org/A138076
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = (-1)^(n+k) * B(n+1,k+1), where B = A060187 (Eulerian
 *            numbers of type B): B(i,1) = B(i,i) = 1, B(i,j) =
 *            (2i-2j+1)*B(i-1,j-1) + (2j-1)*B(i-1,j); a(n) is the n-th entry
 *            of the triangle read by rows, offset 0
 * Range:     i8 n <= 11, i16 n <= 29, i32 n <= 69, i64 n <= 160,
 *            i128 n <= 446, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;   /* 0-based column, 0..r */
    idx_t rows = r + 1;              /* 1-based row index i = r+1 */
    seq_t *cur = mem_new(seq_t, rows + 2);
    cur[1] = 1;
    for (idx_t i = 2; i <= rows; i++) {
        cur[i] = 1;
        for (idx_t j = i - 1; j >= 2; j--) {
            cur[j] = (seq_t)(2 * i - 2 * j + 1) * cur[j - 1] + (seq_t)(2 * j - 1) * cur[j];
        }
        cur[1] = 1;
    }
    seq_t v = cur[k + 1];
    mem_free(cur);
    if ((r + k) & 1) v = -v;
    return v;
}
