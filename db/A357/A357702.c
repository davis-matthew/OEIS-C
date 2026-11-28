/*
 * A357702  Path length (total depths of vertices) of the rooted binary tree
 *          with Colijn-Plazzotta tree number n.
 * https://oeis.org/A357702
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = a(x) + a(y) + A064002(n) - 1, for n>=2, where x =
 *            A002024(n-1), y = A002260(n-1); a(1) = 0. A064002(1) = 1,
 *            A064002(n) = A064002(x) + A064002(y) + 1
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    seq_t *P = mem_new(seq_t, (size_t)n + 1);  /* A064002 */
    seq_t *A = mem_new(seq_t, (size_t)n + 1);  /* this sequence */
    P[1] = (seq_t)1;
    A[1] = (seq_t)0;
    idx_t j = 1, i = 1;  /* pair for p = 1: (i,j) = (1,1); j=A002024(p), i=A002260(p) */
    for (idx_t k = 2; k <= n; ++k) {
        /* pair for p = k-1 is (i,j) */
        P[k] = P[i] + P[j] + (seq_t)1;
        A[k] = A[j] + A[i] + P[k] - (seq_t)1;
        /* advance to the pair for p = k */
        if (i < j) ++i; else { ++j; i = 1; }
    }
    seq_t r = A[n];
    mem_free(P);
    mem_free(A);
    return r;
}
