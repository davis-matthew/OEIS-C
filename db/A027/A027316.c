/*
 * A027316  a(n) = Sum_{k=0..m-1} T(n,k) * T(n,k+1), where m=n for n=0,1,2,3;
 *          m=2n for n >= 4; and T is given by A026082.
 * https://oeis.org/A027316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..m-1} T(n,k)*T(n,k+1), m=n for n<=3, m=2n for
 *            n>=4, T = A026082 (row recurrence
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k), rows built iteratively)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n <= 3) {
        static const int rows[4][4] = {{1,0,0,0},{1,1,0,0},{1,2,1,0},{1,3,3,1}};
        seq_t s = (seq_t)0;
        for (idx_t k = 0; k < n; ++k)
            s += (seq_t)rows[n][k] * (seq_t)rows[n][k + 1];
        return s;
    }
    size_t cap = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    static const int r4[9] = {1,1,4,3,6,3,4,1,1};
    for (int i = 0; i < 9; ++i) prev[i] = (seq_t)r4[i];
    for (idx_t r = 5; r <= n; ++r) {
        idx_t len = 2 * r + 1;
        for (idx_t k = 0; k < len; ++k) {
            if (k == 0 || k == len - 1) cur[k] = (seq_t)1;
            else if (k == 1 || k == len - 2) cur[k] = (seq_t)(r - 3);
            else cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    idx_t len = 2 * n + 1;
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k + 1 < len; ++k)
        s += prev[k] * prev[k + 1];
    mem_free(prev);
    mem_free(cur);
    return s;
}
