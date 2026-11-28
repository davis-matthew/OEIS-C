/*
 * A191360  Number of the diagonal of the Wythoff array that contains n.
 * https://oeis.org/A191360
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A035612(n) - A003603(n), i.e. (column of n in the Wythoff
 *            array) - (row of n)
 * Range:     i8 n <= 80, i16 n <= 80, i32 n <= 80, i64 n <= 80, i128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

seq_t a(idx_t n) {
    uint64_t F[100];
    int k, top, idx[100], cnt = 0, L, i;
    uint64_t rem = (uint64_t)n, x = 0;
    unsigned __int128 y, s;
    uint64_t row, col;
    F[0] = 0; F[1] = 1; F[2] = 1;
    top = 2;
    while (top < 93 && F[top] + F[top - 1] <= (uint64_t)n) {
        F[top + 1] = F[top] + F[top - 1];
        top++;
    }
    for (k = top; k >= 2 && rem > 0; k--) {
        if (F[k] <= rem) {
            rem -= F[k];
            idx[cnt++] = k;
            k--;
        }
    }
    if (cnt == 0) return (seq_t)0;
    L = idx[cnt - 1];
    col = (uint64_t)(L - 1);
    for (i = 0; i < cnt; i++) x += F[idx[i] - (L - 1)];
    y = (unsigned __int128)x + 1;
    s = isqrt_u128(5 * y * y);
    row = (uint64_t)((s - y) / 2);
    return (seq_t)col - (seq_t)row;
}
