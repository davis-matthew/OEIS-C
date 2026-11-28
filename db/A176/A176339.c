/*
 * A176339  Triangle T(n,k) = 1 - A176337(k) - A176337(n-k) + A176337(n) read
 *          by rows.
 * https://oeis.org/A176339
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = 1 - A176337(k) - A176337(n-k) + A176337(n),
 *            A176337(0)=0, A176337(m) = 1 + (1-2^m)*A176337(m-1); a(n) is
 *            read by rows
 * Range:     i8 n <= 10, i16 n <= 21, i32 n <= 36, i64 n <= 66, i128 n <= 136,
 *            big any n
 * Validated: full, pass, 351 terms through n = 350 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *A = mem_new(seq_t, (size_t)r + 1);
    A[0] = (seq_t)0;
    seq_t p = (seq_t)2;
    for (idx_t i = 1; i <= r; i++) {
        A[i] = (seq_t)1 + ((seq_t)1 - p) * A[i - 1];
        p <<= 1;
    }
    seq_t res = (seq_t)1 - A[k] - A[r - k] + A[r];
    mem_free(A);
    return res;
}
