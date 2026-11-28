/*
 * A047084  a(n) = Sum_{i=0..n} A047080(i,n-i).
 * https://oeis.org/A047084
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), T = A047080 triangle (T(i,k)=0 for
 *            k>i); T(h,k) = T(h-1,k-1) + T(h-1,k) - T(h-4,k-2) for h>=4,
 *            T(0,0)=1; T(1,0)=T(1,1)=1; T(2,0..2)=1; T(3,0..3)=1,2,2,1
 * Range:     u8 n <= 13, u16 n <= 26, u32 n <= 52, u64 n <= 104,
 *            u128 n <= 208, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A047084_get(const seq_t *t, long long h, long long k)
{
    if (h < 0 || k < 0 || k > h) return (seq_t)0;
    return t[h * (h + 1) / 2 + k];
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long rows = N + 1;
    size_t len = (size_t)(rows * (rows + 1) / 2);
    seq_t *t = mem_new(seq_t, len);
    if (t == NULL) return (seq_t)0;

    for (long long h = 0; h <= N; ++h) {
        for (long long k = 0; k <= h; ++k) {
            seq_t v;
            if (h == 0) v = 1;
            else if (h == 1) v = 1;
            else if (h == 2) v = 1;
            else if (h == 3) {
                v = (k == 1 || k == 2) ? 2 : 1;
            } else {
                v = A047084_get(t, h - 1, k - 1);
                v += A047084_get(t, h - 1, k);
                v -= A047084_get(t, h - 4, k - 2);
            }
            t[h * (h + 1) / 2 + k] = v;
        }
    }

    seq_t sum = 0;
    for (long long i = (N + 1) / 2; i <= N; ++i) {
        sum += A047084_get(t, i, N - i);
    }
    mem_free(t);
    return sum;
}
