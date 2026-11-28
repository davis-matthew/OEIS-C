/*
 * A246314  Number of odd terms in f^n, where f =
 *          1/x^2+1/x+1+x+x^2+1/y^2+1/y+y+y^2.
 * https://oeis.org/A246314
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of odd coefficients of f^n, f =
 *            x^-2+x^-1+1+x+x^2+y^-2+y^-1+y+y^2; computed over GF(2) as f^n =
 *            prod over set bits 2^k of n of f(x^(2^k),y^(2^k)), on a bitset
 *            grid
 * Range:     u8 n <= 12, u16 n <= 190, u32 n <= 512, u64 n <= 512,
 *            u128 n <= 512, big any n
 * Validated: full, pass, 513 terms through n = 512 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int pc64_a246314(uint64_t v)
{
    int c = 0;
    while (v) { v &= v - 1; ++c; }
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t W = (size_t)(4 * n + 1);
    size_t Wd = (W + 63) / 64;
    size_t total = W * Wd;
    uint64_t *cur = (uint64_t *)calloc(total, sizeof(uint64_t));
    uint64_t *nxt = (uint64_t *)calloc(total, sizeof(uint64_t));
    if (!cur || !nxt) { free(cur); free(nxt); return (seq_t)0; }
    cur[0] = 1;
    /* terms of x^2 y^2 * f */
    static const int tx[9] = {0, 1, 2, 3, 4, 2, 2, 2, 2};
    static const int ty[9] = {2, 2, 2, 2, 2, 0, 1, 3, 4};
    for (int k = 0; k < 63; ++k) {
        if (!((n >> k) & 1)) continue;
        size_t d = (size_t)1 << k;
        memset(nxt, 0, total * sizeof(uint64_t));
        for (int t = 0; t < 9; ++t) {
            size_t sx = (size_t)tx[t] * d, sy = (size_t)ty[t] * d;
            if (sx >= W || sy >= W) continue;
            size_t ws = sx / 64;
            unsigned bs = (unsigned)(sx % 64);
            for (size_t r = 0; r + sy < W; ++r) {
                const uint64_t *src = cur + r * Wd;
                uint64_t *dst = nxt + (r + sy) * Wd;
                for (size_t i = ws; i < Wd; ++i) {
                    uint64_t v = src[i - ws] << bs;
                    if (bs && i - ws >= 1) v |= src[i - ws - 1] >> (64 - bs);
                    dst[i] ^= v;
                }
            }
        }
        uint64_t *tmp = cur; cur = nxt; nxt = tmp;
    }
    seq_t res = 0;
    for (size_t i = 0; i < total; ++i) res += (seq_t)pc64_a246314(cur[i]);
    free(cur);
    free(nxt);
    return res;
}
