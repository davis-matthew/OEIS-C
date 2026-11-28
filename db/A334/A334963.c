/*
 * A334963  a(n) is the least positive multiple of n that has at most two
 *          distinct digits.
 * https://oeis.org/A334963
 *
 * Offset:    102    (a(102) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   least positive multiple of n with at most two distinct digits: minimum over digit pairs
 *            {u, v} of the BFS-least multiple using only u and v (exact)
 * Range:     u8 none, u16 n <= 169, u32 n <= 809, u64 n <= 10101,
 *            u128 n <= 10101, big any n
 * Validated: full, pass, 9999 terms through n = 10101 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* For digits u < v the numbers over {u, v} are visited by BFS on remainders
   mod n in increasing order (start digits nonzero, then append u before v):
   the first to reach 0 is the least multiple for that pair (if any).  The
   overall answer is the least over all pairs (single-digit numbers included,
   as u = v pairs are covered by {0, d} and {d, d'} with leading d). */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    int64_t *par = (int64_t *)malloc(N * sizeof(int64_t));
    unsigned char *dig = (unsigned char *)malloc(N), *vis = (unsigned char *)malloc(N);
    uint64_t *q = (uint64_t *)malloc(N * sizeof(uint64_t));
    unsigned char *s = (unsigned char *)malloc(N + 1);
    bn best = {0}, cur = {0};
    int have = 0;
    for (unsigned u = 0; u <= 9; u++)
        for (unsigned v = u + 1; v <= 9; v++) {
            for (uint64_t i = 0; i < N; i++) vis[i] = 0;
            uint64_t qh = 0, qt = 0;
            unsigned ds[2] = {u, v};
            for (int t = 0; t < 2; t++) {
                unsigned d = ds[t];
                if (d == 0) continue;
                uint64_t r = d % N;
                if (vis[r]) continue;
                vis[r] = 1; par[r] = -1; dig[r] = (unsigned char)d; q[qt++] = r;
            }
            while (qh < qt && !vis[0]) {
                uint64_t r = q[qh++];
                for (int t = 0; t < 2 && !vis[0]; t++) {
                    uint64_t x = (r * 10 + ds[t]) % N;
                    if (vis[x]) continue;
                    vis[x] = 1; par[x] = (int64_t)r; dig[x] = (unsigned char)ds[t]; q[qt++] = x;
                }
            }
            if (!vis[0]) continue;
            uint64_t len = 0;
            for (int64_t r = 0; r >= 0; r = par[r]) s[len++] = dig[r];
            bn_set_u64(&cur, 0);
            for (uint64_t i = len; i-- > 0;) { bn_mul_u32(&cur, 10); bn_add_u64(&cur, s[i]); }
            if (!have || bn_cmp(&cur, &best) < 0) { bn_copy(&best, &cur); have = 1; }
        }
    seq_t r = bn_to_seq(&best);
    free(par); free(dig); free(vis); free(q); free(s); bn_free(&best); bn_free(&cur);
    return r;
}
