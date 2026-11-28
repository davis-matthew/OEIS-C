/*
 * A047142  T(n,n), array T as in A047140.
 * https://oeis.org/A047142
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n) of A047140, T(h,k) = T(h-1,k) + [up-step allowed
 *            at x=h from y=k-1] * T(h,k-1), T(0,k) = 1, T(h,0) = 1; computed
 *            by column DP
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 18, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A047142_up_allowed(long long h, long long y)
{
    long long f = (4 * h) / 3;
    long long s = (4 * h + 2) / 3;
    if (f == s) return true;
    return y != f;
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    seq_t *col = mem_new(seq_t, (size_t)N + 1);
    long long h, k;
    for (k = 0; k <= N; ++k) col[k] = (seq_t)1;
    for (h = 1; h <= N; ++h) {
        for (k = 1; k <= N; ++k) {
            if (A047142_up_allowed(h, k - 1))
                col[k] += col[k - 1];
        }
    }
    seq_t r = col[N];
    mem_free(col);
    return r;
}
