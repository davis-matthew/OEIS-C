/*
 * A027257  a(n) = self-convolution of row n of array T given by A025177.
 * https://oeis.org/A027257
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{s=0..2n} T(n,s)^2 (middle term of the
 *            self-convolution of the symmetric row n of A025177), T(n,s) =
 *            A027907(n-1,s) + A027907(n-1,s-2) for n>=1; a(0)=1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    size_t len = 2 * N + 1;
    seq_t *P = mem_new(seq_t, len + 2);
    /* P holds trinomial row m (indices 0..2m); start with row 0 */
    P[0] = 1;
    for (size_t m = 1; m + 1 <= N; ++m) {
        for (size_t k = 2 * m + 1; k-- > 0;) {
            seq_t v = P[k];
            if (k >= 1) v += P[k - 1];
            if (k >= 2) v += P[k - 2];
            P[k] = v;
        }
    }
    /* P is row n-1, indices 0..2n-2 */
    seq_t sum = 0;
    for (size_t s = 0; s <= 2 * N; ++s) {
        seq_t d = 0;
        if (s <= 2 * N - 2) d += P[s];
        if (s >= 2 && s - 2 <= 2 * N - 2) d += P[s - 2];
        sum += d * d;
    }
    mem_free(P);
    return sum;
}
