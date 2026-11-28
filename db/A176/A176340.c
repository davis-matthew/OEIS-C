/*
 * A176340  Triangle T(n,k) = 1 - A176338(k) - A176338(n-k) + A176338(n) read
 *          by rows.
 * https://oeis.org/A176340
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = 1 - A176338(k) - A176338(n-k) + A176338(n),
 *            A176338(0)=0, A176338(j) = 1 + (1-3^j)*A176338(j-1); a(m) is
 *            read by rows, row n having n+1 terms
 * Range:     i8 n <= 6, i16 n <= 15, i32 n <= 21, i64 n <= 45, i128 n <= 91,
 *            big any n
 * Validated: full, pass, 351 terms through n = 350 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"

seq_t a(idx_t m)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m)
        r++;
    idx_t k = m - r * (r + 1) / 2;

    seq_t *A = mem_new(seq_t, (size_t)r + 1);
    seq_t pow_three = 1;
    A[0] = 0;
    for (idx_t j = 1; j <= r; ++j) {
        pow_three *= (seq_t)3;
        A[j] = 1 + ((1 - pow_three) * A[j - 1]);
    }
    seq_t res = 1 - A[k] - A[r - k] + A[r];
    mem_free(A);
    return res;
}
