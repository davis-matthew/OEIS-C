/*
 * A047045  T(n,n-3), array T as in A047040; T(n-3,n), array T given by
 *          A047050.
 * https://oeis.org/A047045
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-3) in A047040, where T(h,k) counts unit-step
 *            up/right lattice paths (0,0)->(h,k) that never touch the line
 *            y=3x/4 except at x=0 or x=h. Computed by a DP over the grid,
 *            keeping paths on the same side of the line
 * Range:     u8 n <= 8, u16 n <= 13, u32 n <= 20, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static long long A047045_side(long long h, long long k)
{
    return 4 * k - 3 * h;
}

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    size_t H = (size_t)n;
    size_t K = (size_t)(n - 3);
    size_t cols = K + 1;
    seq_t *val = mem_new(seq_t, (H + 1) * cols);
    if (!val) return (seq_t)0;

    for (size_t h = 0; h <= H; ++h) {
        for (size_t k = 0; k <= K; ++k) {
            if (h == 0 && k == 0) {
                val[0] = 1;
                continue;
            }
            long long s = A047045_side((long long)h, (long long)k);
            seq_t v = 0;
            if (s != 0) {
                if (h > 0) {
                    if (h == 1 && k == 0) v += val[0];
                    else if (A047045_side((long long)h - 1, (long long)k) * s > 0)
                        v += val[(h - 1) * cols + k];
                }
                if (k > 0) {
                    if (h == 0 && k == 1) v += val[0];
                    else if (A047045_side((long long)h, (long long)k - 1) * s > 0)
                        v += val[h * cols + k - 1];
                }
            } else {
                if (h > 0 && A047045_side((long long)h - 1, (long long)k) > 0)
                    v += val[(h - 1) * cols + k];
                if (k > 0 && A047045_side((long long)h, (long long)k - 1) < 0)
                    v += val[h * cols + k - 1];
            }
            val[h * cols + k] = v;
        }
    }
    seq_t res = val[H * cols + K];
    mem_free(val);
    return res;
}
