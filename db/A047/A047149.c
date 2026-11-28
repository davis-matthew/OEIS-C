/*
 * A047149  T(2n,n), array T as in A047140.
 * https://oeis.org/A047149
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n) of A047140, T(h,k) = number of up/right lattice
 *            paths (0,0)->(h,k) with no up-step crossing y=4x/3; computed by
 *            column DP: T(h,k) = T(h-1,k) + [up allowed at x=h from y=k-1] *
 *            T(h,k-1), T(0,0)=1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A047149_up_allowed(long long h, long long y_start)
{
    long long f = (4 * h) / 3;
    long long s = (4 * h + 2) / 3;
    if (f == s) return true;
    return !(y_start == f && y_start + 1 == s);
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long h, k;
    seq_t *col = mem_new(seq_t, (size_t)(N + 1));
    col[0] = (seq_t)1;
    for (h = 0; h <= 2 * N; ++h) {
        for (k = 1; k <= N; ++k) {
            if (A047149_up_allowed(h, k - 1))
                col[k] += col[k - 1];
        }
    }
    seq_t r = col[N];
    mem_free(col);
    return r;
}
