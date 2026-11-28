/*
 * A101845  Triangle formed by left half of A101842, read by rows.
 * https://oeis.org/A101845
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(m), read by rows, is T(n,k) of A101842 for k=-n..-1 (left half
 *            of row n). T(1,-1)=T(1,0)=1; T(n,k) = (n-k)*T(n-1,k-1) +
 *            T(n-1,k) + (n+k+1)*T(n-1,k+1), k=-n..n-1
 * Range:     u8 n <= 13, u16 n <= 26, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t m)
{
    if (m == 0) return (seq_t)0;
    /* row n: smallest n with n(n+1)/2 >= m */
    idx_t n = 1;
    while (n * (n + 1) / 2 < m) ++n;
    idx_t j = m - n * (n - 1) / 2;   /* 1..n */

    idx_t size = 2 * n + 3;
    seq_t *prev = mem_new(seq_t, size);
    seq_t *cur  = mem_new(seq_t, size);
    /* index of column k in row r buffers: k + n + 1 */
    prev[n] = (seq_t)1;
    prev[n + 1] = (seq_t)1;
    for (idx_t r = 2; r <= n; ++r) {
        for (idx_t i = 0; i < size; ++i) cur[i] = 0;
        for (idx_t t = 0; t < 2 * r; ++t) {
            /* k = -r + t, idx = k + n + 1 = n + 1 - r + t */
            idx_t idx = n + 1 - r + t;
            seq_t kk_minus = (seq_t)(r + r - t);      /* r - k = 2r - t */
            seq_t kk_plus  = (seq_t)(t + 1);          /* r + k + 1 = t + 1 */
            seq_t v = kk_minus * prev[idx - 1] + prev[idx] + kk_plus * prev[idx + 1];
            cur[idx] = v;
        }
        seq_t *tmp = prev; prev = cur; cur = tmp;
    }
    seq_t res = prev[j];
    mem_free(prev);
    mem_free(cur);
    return res;
}
