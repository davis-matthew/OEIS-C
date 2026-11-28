/*
 * A192683  Floor-Sqrt transform of numbers of A078679 (Grand Motzkin paths
 *          with no zigzags).
 * https://oeis.org/A192683
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(sqrt(A078679(n))), where A078679(n) is computed by
 *            a dynamic program over Grand Motzkin paths (steps U, D, H at any
 *            height, ending at height 0) that tracks the last steps so UDU
 *            and DUD never occur. Only additions are used, so values stay
 *            exact modulo 2^w in native builds
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 23, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A078679_res = NULL;
static idx_t A078679_res_len = 0;

/* states: 0 = start or last step H, 1 = last U (not after D),
           2 = last D (not after U), 3 = ends DU, 4 = ends UD */
static void A078679_compute(idx_t N)
{
    idx_t W = 2 * N + 1;
    seq_t *cur = mem_new(seq_t, 5 * W);
    seq_t *nxt = mem_new(seq_t, 5 * W);
    seq_t *res = mem_new(seq_t, N + 1);
    if (!cur || !nxt || !res) exit(1);
    for (idx_t i = 0; i < 5 * W; ++i) { cur[i] = 0; nxt[i] = 0; }
    cur[0 * W + N] = 1;
    res[0] = 1;
    for (idx_t k = 1; k <= N; ++k) {
        idx_t lo = N - (k - 1), hi = N + (k - 1);
        for (idx_t s = 0; s < 5; ++s)
            for (idx_t h = lo - 1; h <= hi + 1; ++h) nxt[s * W + h] = 0;
        for (idx_t h = lo; h <= hi; ++h) {
            seq_t v0 = cur[0 * W + h], v1 = cur[1 * W + h], v2 = cur[2 * W + h];
            seq_t v3 = cur[3 * W + h], v4 = cur[4 * W + h];
            /* H step from any state -> state 0 */
            nxt[0 * W + h] += v0 + v1 + v2 + v3 + v4;
            /* U step: from 0,1,3 -> 1 ; from 2 -> 3 ; from 4 forbidden */
            nxt[1 * W + h + 1] += v0 + v1 + v3;
            nxt[3 * W + h + 1] += v2;
            /* D step: from 0,2,4 -> 2 ; from 1 -> 4 ; from 3 forbidden */
            nxt[2 * W + h - 1] += v0 + v2 + v4;
            nxt[4 * W + h - 1] += v1;
        }
        seq_t t = 0;
        for (idx_t s = 0; s < 5; ++s) t += nxt[s * W + N];
        res[k] = t;
        seq_t *tmp = cur; cur = nxt; nxt = tmp;
    }
    mem_free(cur);
    mem_free(nxt);
    if (A078679_res) mem_free(A078679_res);
    A078679_res = res;
    A078679_res_len = N + 1;
}

static seq_t A078679_a(idx_t n)
{
    if (n >= A078679_res_len) {
        idx_t N = n;
        if (N < 2 * A078679_res_len) N = 2 * A078679_res_len;
        if (N < 32) N = 32;
        A078679_compute(N);
    }
    return A078679_res[n];
}

static seq_t floor_sqrt_val(seq_t v)
{
    if (v < 2) return v;
    seq_t x = 1;
    seq_t t = v;
    while (t > 0) { t >>= 2; x <<= 1; }
    for (;;) {
        seq_t y = (x + v / x) / 2;
        if (y >= x) break;
        x = y;
    }
    return x;
}

seq_t a(idx_t n)
{
    return floor_sqrt_val(A078679_a(n));
}
