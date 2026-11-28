/*
 * A381160  a(n) is the permanent of the n X n matrix whose element (i,j) is
 *          equal to A008277(i+3, j) with 1 <= i,j <= n.
 * https://oeis.org/A381160
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = A008277(i+3,j) =
 *            S2(i+3,j), 1 <= i,j <= n; computed by a DP over the 3 unused
 *            columns (row i uses only columns <= i+3). a(0) = 1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 7, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    size_t N = (size_t)n;
    size_t D = N + 4;
    /* Stirling numbers of the second kind, rows 0..N+3 */
    seq_t *S = mem_new(seq_t, D * D);
    S[0] = 1;
    for (size_t r = 1; r < D; ++r) {
        for (size_t k = 1; k <= r; ++k) {
            seq_t v = S[(r - 1) * D + (k - 1)];
            if (k < r) v += S[(r - 1) * D + k] * (seq_t)k;
            S[r * D + k] = v;
        }
    }
    size_t tot = D * D * D;
    seq_t *cur = mem_new(seq_t, tot);
    seq_t *nxt = mem_new(seq_t, tot);
    /* state: unused columns a<b<c, index (a*D+b)*D+c */
    cur[(1 * D + 2) * D + 3] = 1;
    for (size_t i = 1; i <= N; ++i) {
        for (size_t t = 0; t < tot; ++t) nxt[t] = 0;
        size_t d = i + 3;
        size_t row = i + 3;
        for (size_t x = 1; x <= i + 2; ++x)
            for (size_t y = x + 1; y <= i + 2; ++y)
                for (size_t z = y + 1; z <= i + 2; ++z) {
                    seq_t v = cur[(x * D + y) * D + z];
                    if (v == 0) continue;
                    /* remove x: unused y,z,d */
                    nxt[(y * D + z) * D + d] += v * S[row * D + x];
                    /* remove y: x,z,d */
                    nxt[(x * D + z) * D + d] += v * S[row * D + y];
                    /* remove z: x,y,d */
                    nxt[(x * D + y) * D + d] += v * S[row * D + z];
                    /* remove d: x,y,z */
                    nxt[(x * D + y) * D + z] += v * S[row * D + d];
                }
        seq_t *tmp = cur; cur = nxt; nxt = tmp;
    }
    seq_t res = cur[((N + 1) * D + (N + 2)) * D + (N + 3)];
    mem_free(S);
    mem_free(cur);
    mem_free(nxt);
    return res;
}
