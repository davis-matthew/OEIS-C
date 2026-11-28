/*
 * A027205  a(n) = Sum_{k=0..n} (k+1) * A026714(n, k).
 * https://oeis.org/A027205
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*A026714(n,k), computed from the
 *            A026714 triangle recurrence with T(0,0)=1, T(n,0)=T(n,n)=1
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 23, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static seq_t A027205_sum(idx_t n)
{
    size_t len = (size_t)n + 2;
    seq_t *p0 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *prev2 = p0, *prev1 = p1, *cur = p2;
    seq_t res;
    idx_t i, j;

    prev1[0] = 1; /* row 0 */
    for (i = 1; i <= n; i++) {
        cur[0] = 1;
        cur[i] = 1;
        idx_t h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        for (j = 1; j < i; j++) {
            seq_t v = prev1[j - 1] + prev1[j];
            if (i >= 2 && (j == h1 || j == h2 || j == h3))
                v += prev2[j - 1];
            cur[j] = v;
        }
        seq_t *t = prev2;
        prev2 = prev1;
        prev1 = cur;
        cur = t;
    }
    res = 0;
    for (j = 0; j <= n; j++)
        res += (seq_t)(j + 1) * prev1[j];
    mem_free(p0);
    mem_free(p1);
    mem_free(p2);
    return res;
}

seq_t a(idx_t n)
{
    return A027205_sum(n);
}
