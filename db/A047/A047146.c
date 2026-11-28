/*
 * A047146  T(n,n+1), array T as in A047140.
 * https://oeis.org/A047146
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+1) of A047140: T(h,k) = T(h-1,k) + [up-step at x=h
 *            from y=k-1 allowed]*T(h,k-1), T(0,k)=1; an up-step from y at x=h
 *            is forbidden iff 3h mod 3 != 0 and y = floor(4h/3)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A047146_up_allowed(long long h, long long y)
{
    if (h % 3 == 0) return true;
    return y != (4 * h) / 3;
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long K = N + 1;
    seq_t *col = mem_new(seq_t, (size_t)(K + 1));
    long long h, k;
    for (k = 0; k <= K; ++k) col[k] = (seq_t)1;   /* h = 0 column */
    for (h = 1; h <= N; ++h) {
        for (k = 1; k <= K; ++k) {
            if (A047146_up_allowed(h, k - 1))
                col[k] = col[k] + col[k - 1];
        }
    }
    seq_t r = col[K];
    mem_free(col);
    return r;
}
