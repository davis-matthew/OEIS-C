/*
 * A107729  Triangle T(n,k), 0 <= k <= n, read by rows, defined by T(0,0) = 1;
 *          T(0,k) = 0 if k < 0 or if k > 0; T(n,k) = k*T(n-1,k-1) +
 *          (k+2)*T(n-1,k+1).
 * https://oeis.org/A107729
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(0,0)=1; T(n,k) = k*T(n-1,k-1) + (k+2)*T(n-1,k+1), with
 *            T(n,k)=0 outside 0<=k<=n; a(n) is the triangle read by rows
 * Range:     u8 n <= 20, u16 n <= 39, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 56 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0, rem = n, i, k;
    while (rem > r) {
        rem -= r + 1;
        r++;
    }
    seq_t *prev = mem_new(seq_t, (size_t)(r + 4));
    seq_t *cur = mem_new(seq_t, (size_t)(r + 4));
    seq_t res;
    prev[0] = 1;
    for (i = 1; i <= r; i++) {
        for (k = 0; k <= i; k++) {
            seq_t v = 0;
            if (k >= 1) v += (seq_t)k * prev[k - 1];
            v += ((seq_t)k + 2) * prev[k + 1];
            cur[k] = v;
        }
        cur[i + 1] = 0;
        cur[i + 2] = 0;
        seq_t *t = prev;
        prev = cur;
        cur = t;
    }
    res = prev[rem];
    mem_free(prev);
    mem_free(cur);
    return res;
}
