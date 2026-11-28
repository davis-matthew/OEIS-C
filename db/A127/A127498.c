/*
 * A127498  Secondary diagonal of triangle A127496: a(n) = A127496(n+1,n) for
 *          n>=0.
 * https://oeis.org/A127498
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A127496(n+1,n), where row 0 of A127496 is [1] and row r+1
 *            is the partial sums of row r followed by r+1 more copies of the
 *            last partial sum; computed by iterating rows truncated to n+1
 *            columns
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t cap = n + 1;
    seq_t *cur = mem_new(seq_t, cap);
    cur[0] = 1;
    idx_t L = 1;   /* true length of the current row */
    idx_t m = 1;   /* stored length = min(L, cap) */
    for (idx_t r = 0; r <= n; r++) {
        idx_t Ln = L + r + 1;
        idx_t mn = Ln < cap ? Ln : cap;
        seq_t sum = 0;
        for (idx_t i = 0; i < m; i++) {
            sum += cur[i];
            cur[i] = sum;
        }
        for (idx_t i = m; i < mn; i++) {
            cur[i] = sum;
        }
        L = Ln;
        m = mn;
    }
    seq_t res = cur[n];
    mem_free(cur);
    return res;
}
