/*
 * A027269  a(n) = Sum_{k=0..2n-2} T(n,k) * T(n,k+2), with T given by A026536.
 * https://oeis.org/A027269
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-2} T(n,k)*T(n,k+2), T = A026536 triangle
 *            (row n has 2n+1 entries), built row by row
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 26, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t len = 2 * n + 1;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    for (idx_t i = 0; i <= n; ++i) {
        cur[0] = (seq_t)1;
        cur[2 * i] = (seq_t)1;
        if (i >= 1) {
            seq_t h = (seq_t)(i / 2);
            cur[1] = h;
            cur[2 * i - 1] = h;
        }
        if (i >= 2) {
            if ((i & 1) == 0) {
                for (idx_t j = 2; j <= 2 * i - 2; ++j)
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            } else {
                for (idx_t j = 2; j <= 2 * i - 2; ++j)
                    cur[j] = prev[j - 2] + prev[j];
            }
        }
        if (i == n) break;
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k + 2 <= 2 * n; ++k)
        s += cur[k] * cur[k + 2];
    mem_free(prev);
    mem_free(cur);
    return s;
}
