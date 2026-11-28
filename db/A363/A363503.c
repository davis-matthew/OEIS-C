/*
 * A363503  a(n+1) = 2*a(n) + A298338(n-1), with a(1) = 1.
 * https://oeis.org/A363503
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n+1) = 2*a(n) + A298338(n-1), a(1) = 1; A298338(k) =
 *            A298338(k-1) + A298338(k-2) + A298338(floor(k/2)),
 *            A298338(0)=A298338(1)=A298338(2)=1
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 31, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t m = (size_t)n + 1;
    seq_t *A = mem_new(seq_t, m + 3);
    A[0] = (seq_t)1; A[1] = (seq_t)1; A[2] = (seq_t)1;
    for (size_t i = 3; i <= m; ++i)
        A[i] = A[i-1] + A[i-2] + A[i/2];
    seq_t r = (seq_t)1;
    for (size_t k = 2; k <= (size_t)n; ++k)
        r = r * 2 + A[k-2];
    mem_free(A);
    return r;
}
