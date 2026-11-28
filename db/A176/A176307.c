/*
 * A176307  Triangle T(n,k) = 1 + A176304(k) + A176304(n-k) - A176304(n), read
 *          by rows.
 * https://oeis.org/A176307
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = 1 + A176304(k) + A176304(n-k) - A176304(n), read by
 *            rows; A176304(0)=0, A176304(m) = (-1)^m * m * A176304(m-1) - 1
 * Range:     i8 n <= 15, i16 n <= 36, i32 n <= 91, i64 n <= 231,
 *            i128 n <= 595, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A176307_a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *A = mem_new(seq_t, r + 1);
    A[0] = 0;
    for (idx_t i = 1; i <= r; ++i) {
        seq_t v = (seq_t)i * A[i - 1];
        if (i & 1) v = -v;
        A[i] = v - 1;
    }
    seq_t res = 1 + A[k] + A[r - k] - A[r];
    mem_free(A);
    return res;
}

seq_t a(idx_t n)
{
    return A176307_a(n);
}
