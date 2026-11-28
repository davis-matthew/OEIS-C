/*
 * A027260  a(n) = Sum_{k=0..2n-3} T(n,k) * T(n,k+3), with T given by A025177.
 * https://oeis.org/A027260
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-3} T(n,k)*T(n,k+3), T(n,k) = A(n,k) -
 *            A(n-1,k-1) (A025177), A = trinomial array A027907 (A(n,k) =
 *            A(n-1,k)+A(n-1,k-1)+A(n-1,k-2), A(0,0)=1)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 11, u64 n <= 21, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < 3) return 0;
    size_t sz = (size_t)(2 * n + 3);
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    seq_t *T = mem_new(seq_t, sz);
    prev[0] = 1;
    for (idx_t m = 1; m <= n; ++m) {
        for (idx_t k = 0; k <= 2 * m; ++k) {
            seq_t v = prev[k];
            if (k >= 1) v += prev[k - 1];
            if (k >= 2) v += prev[k - 2];
            cur[k] = v;
        }
        if (m < n) {
            seq_t *t = prev; prev = cur; cur = t;
        }
    }
    /* prev = row n-1, cur = row n */
    for (idx_t k = 0; k <= 2 * n; ++k) {
        seq_t v = cur[k];
        if (k >= 1) v -= prev[k - 1];
        T[k] = v;
    }
    seq_t sum = 0;
    for (idx_t k = 0; k + 3 <= 2 * n; ++k) {
        sum += T[k] * T[k + 3];
    }
    mem_free(prev);
    mem_free(cur);
    mem_free(T);
    return sum;
}
