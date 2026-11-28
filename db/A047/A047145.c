/*
 * A047145  T(n,n-3), array T as in A047140.
 * https://oeis.org/A047145
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-3) in A047140 (lattice paths with up/right steps,
 *            no up-step crossing y=4x/3); computed by DP over columns,
 *            T(0,k)=1, T(h,k)=T(h-1,k)+[up allowed]*T(h,k-1)
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 19, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    unsigned long long K = (unsigned long long)(n - 3);
    unsigned long long H = (unsigned long long)n;
    seq_t *col = mem_new(seq_t, (size_t)(K + 1));
    unsigned long long k, h;
    for (k = 0; k <= K; ++k) col[k] = (seq_t)1;
    for (h = 1; h <= H; ++h) {
        unsigned long long f = (4ULL * h) / 3ULL;
        bool frac = ((4ULL * h) % 3ULL) != 0;
        for (k = 1; k <= K; ++k) {
            bool blocked = frac && ((k - 1) == f);
            if (!blocked)
                col[k] = col[k] + col[k - 1];
        }
    }
    seq_t r = col[K];
    mem_free(col);
    return r;
}
