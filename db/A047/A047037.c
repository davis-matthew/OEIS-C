/*
 * A047037  T(n,n+2), array T as in A004730.
 * https://oeis.org/A047037
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   T(n,k) = T(n-1,k) + T(n,k-1) with T(0,k) = 1, T(n,0) = 0 (n>=1),
 *            and T(n,k) = 0 whenever n >= 4k; a(n) = T(n,n+2). (This array
 *            definition was inferred from the listed terms.)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t K = n + 2;
    seq_t *r = mem_new(seq_t, (size_t)(K + 1));
    for (idx_t k = 0; k <= K; k++) r[k] = 1;
    for (idx_t m = 1; m <= n; m++) {
        r[0] = 0;
        for (idx_t k = 1; k <= K; k++) {
            r[k] = r[k] + r[k - 1];
            if (m >= 4 * k) r[k] = 0;
        }
    }
    seq_t res = r[K];
    mem_free(r);
    return res;
}
