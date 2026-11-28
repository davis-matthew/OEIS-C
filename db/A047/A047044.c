/*
 * A047044  T(n,n-2), array T as in A047040; T(n-2,n), array T given by
 *          A047050.
 * https://oeis.org/A047044
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-2), where T(h,k) = number of up/right lattice paths
 *            from (0,0) to (h,k) that never touch or cross the line y = 3x/4
 *            except at the endpoints; computed by DP separately for the
 *            region above (4k-3h > 0) and the region below (4k-3h < 0) the
 *            line
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 20, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long H = (long long)n;
    long long K = H - 2;
    if (K < 0) return (seq_t)0;
    long long cols = K + 1;
    size_t sz = (size_t)((H + 1) * cols);
    seq_t *above = mem_new(seq_t, sz);
    seq_t *below = mem_new(seq_t, sz);

    for (long long h = 0; h <= H; ++h) {
        for (long long k = 0; k <= K; ++k) {
            long long D = 4 * k - 3 * h;
            long long id = h * cols + k;
            if (h == 0 && k == 0) {
                above[id] = 1;
                below[id] = 1;
            } else if (D > 0) {
                seq_t v = 0;
                if (h > 0) v += above[id - cols];
                if (k > 0) v += above[id - 1];
                above[id] = v;
            } else if (D < 0) {
                seq_t v = 0;
                if (h > 0) v += below[id - cols];
                if (k > 0) v += below[id - 1];
                below[id] = v;
            }
            /* D == 0 (not origin): unreachable as an intermediate point */
        }
    }

    seq_t res = 0;
    {
        long long D = 4 * K - 3 * H;
        long long id = H * cols + K;
        if (D > 0) {
            res = above[id];
        } else if (D < 0) {
            res = below[id];
        } else {
            if (H > 0) res += above[id - cols];
            if (K > 0) res += below[id - 1];
        }
    }
    mem_free(above);
    mem_free(below);
    return res;
}
