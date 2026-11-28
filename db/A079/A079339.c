/*
 * A079339  Least k such that the decimal representation of k*n contains only
 *          1's and 0's.
 * https://oeis.org/A079339
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = M/n, M the least positive multiple of n with only digits 0 and 1
 *            (BFS on remainders; exact)
 * Range:     u8 n <= 8, u16 n <= 8, u32 n <= 98, u64 n <= 998,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* BFS over remainders mod n starting from 1, appending 0 before 1: the queue
   holds 0/1-strings in increasing numeric order, so the first to reach
   remainder 0 is the least such multiple (one always exists). */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    int64_t *par = (int64_t *)malloc(N * sizeof(int64_t));
    unsigned char *dig = (unsigned char *)malloc(N), *vis = (unsigned char *)calloc(N, 1);
    uint64_t *q = (uint64_t *)malloc(N * sizeof(uint64_t)), qh = 0, qt = 0;
    uint64_t r0 = 1 % N;
    vis[r0] = 1; par[r0] = -1; dig[r0] = 1; q[qt++] = r0;
    while (!vis[0]) {
        uint64_t r = q[qh++];
        for (unsigned d = 0; d <= 1 && !vis[0]; d++) {
            uint64_t t = (r * 10 + d) % N;
            if (vis[t]) continue;
            vis[t] = 1; par[t] = (int64_t)r; dig[t] = (unsigned char)d; q[qt++] = t;
        }
    }
    unsigned char *s = (unsigned char *)malloc(N + 1);
    uint64_t len = 0;
    for (int64_t r = 0; r >= 0; r = par[r]) s[len++] = dig[r];   /* least significant first */
    bn M = {0}, D = {0}, Q = {0};
    bn_set_u64(&M, 0);
    for (uint64_t i = len; i-- > 0;) { bn_mul_u32(&M, 10); bn_add_u64(&M, s[i]); }
    bn_set_u64(&D, N);
    bn_divmod(&Q, NULL, &M, &D);
    seq_t v = bn_to_seq(&Q);
    free(par); free(dig); free(vis); free(q); free(s);
    bn_free(&M); bn_free(&D); bn_free(&Q);
    return v;
}
