/*
 * A168259  Eigensequence of triangle A168258.
 * https://oeis.org/A168259
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  eigen, nonn
 * Formula:   a(n) = v(n+1), where v(1) = 1 and, for m >= 2, v(m) =
 *            Sum_{c=1..m-1} min(m-c, floor(m/2)) * v(c) (v is the fixed
 *            vector of the shifted triangle A168258)
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 24, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t N = n + 1;
    seq_t *v = mem_new(seq_t, N + 1);
    v[1] = 1;
    for (idx_t m = 2; m <= N; m++) {
        idx_t h = m / 2;
        seq_t s = 0;
        for (idx_t c = 1; c < m; c++) {
            idx_t w = m - c;
            if (w > h) w = h;
            s += (seq_t)w * v[c];
        }
        v[m] = s;
    }
    seq_t r = v[N];
    mem_free(v);
    return r;
}
