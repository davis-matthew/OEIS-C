/*
 * A027258  a(n) = Sum_{k=0..2n-1} T(n,k) * T(n,k+1), with T given by A025177.
 * https://oeis.org/A027258
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-1} T(n,k)*T(n,k+1), where T(n,k) = A025177
 *            triangle (row n has 2n+1 terms): T(n,k) = A(n,k) - A(n-1,k-1), A
 *            = trinomial coefficients (rows built by
 *            A(m,k)=A(m-1,k)+A(m-1,k-1)+A(m-1,k-2))
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 21, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A027258_a_impl(idx_t n) {
    size_t len = (size_t)(2 * n + 3);
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    cur[0] = 1;
    for (idx_t m = 1; m <= n; ++m) {
        seq_t *t = prev; prev = cur; cur = t;
        for (idx_t k = 0; k <= 2 * m; ++k) {
            seq_t v = prev[k];
            if (k >= 1) v += prev[k - 1];
            if (k >= 2) v += prev[k - 2];
            cur[k] = v;
        }
    }
    /* cur = trinomial row n, prev = row n-1 */
    seq_t sum = 0;
    seq_t tk = cur[0];
    for (idx_t k = 0; k < 2 * n; ++k) {
        seq_t tk1 = cur[k + 1] - prev[k];
        sum += tk * tk1;
        tk = tk1;
    }
    mem_free(prev);
    mem_free(cur);
    return sum;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    return A027258_a_impl(n);
}
