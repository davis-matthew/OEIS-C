/*
 * A047148  T(n,n+3), array T as in A047140.
 * https://oeis.org/A047148
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+3), where T(h,k) = number of lattice paths from
 *            (0,0) to (h,k) with up/right steps and no up-step crossing
 *            y=4x/3 (array A047140): T(0,0)=1, T(h,k) = T(h-1,k) + [up-step
 *            from (h,k-1) allowed]*T(h,k-1)
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 17, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A047148_up_allowed(long long h, long long y_start)
{
    long long f = (4 * h) / 3;
    long long s = (4 * h + 2) / 3;
    if (f == s) return true;
    return !(y_start == f && y_start + 1 == s);
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long K = N + 3;
    seq_t *col = mem_new(seq_t, (size_t)(K + 1));
    long long h, k;
    for (h = 0; h <= N; ++h) {
        for (k = 0; k <= K; ++k) {
            if (h == 0 && k == 0) {
                col[0] = (seq_t)1;
                continue;
            }
            seq_t val = 0;
            if (h > 0)
                val = col[k];
            if (k > 0 && A047148_up_allowed(h, k - 1))
                val += col[k - 1];
            col[k] = val;
        }
    }
    seq_t r = col[K];
    mem_free(col);
    return r;
}
