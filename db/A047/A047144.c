/*
 * A047144  T(n,n-2), array T as in A047140.
 * https://oeis.org/A047144
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-2), where T(h,k) = T(h-1,k) + [up-step
 *            (h,k-1)->(h,k) allowed]*T(h,k-1), T(0,0) = 1; an up-step at x=h
 *            is forbidden iff floor(4h/3) = k-1 and ceil(4h/3) = k (A047140).
 *            Computed by row-by-row DP
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 19, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A047144_up_ok(long long h, long long y)
{
    long long f = (4 * h) / 3;
    long long s = (4 * h + 2) / 3;
    if (f == s) return true;
    return !(y == f && y + 1 == s);
}

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    long long N = (long long)n;
    long long K = N - 2;
    seq_t *c = mem_new(seq_t, (size_t)(K + 1));
    long long h, k;
    c[0] = (seq_t)1;
    for (k = 1; k <= K; ++k) c[k] = c[k - 1];
    for (h = 1; h <= N; ++h) {
        for (k = 1; k <= K; ++k) {
            if (A047144_up_ok(h, k - 1))
                c[k] = c[k] + c[k - 1];
        }
    }
    seq_t r = c[K];
    mem_free(c);
    return r;
}
