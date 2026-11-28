/*
 * A096686  Least k such that decimal representation of k*n contains only
 *          digits 0 and 7.
 * https://oeis.org/A096686
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn, look
 * Formula:   a(n) = M/n, M the least positive multiple of n with only digits 0 and 7
 * Range:     u8 n <= 2, u16 n <= 8, u32 n <= 71, u64 n <= 998,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* BFS over remainders mod n of numbers written with digits 0 and 7, starting
   from 7 and appending 0 before 7: the queue holds them in increasing order,
   so the first to reach remainder 0 is the least such multiple M (one exists:
   it is 7 times a 0/1-multiple of n).  a(n) = M/n, formed exactly. */
seq_t a(idx_t n)
{
    const unsigned D = 7;
    uint64_t N = (uint64_t)n;
    int64_t *par = (int64_t *)malloc(N * sizeof(int64_t));
    unsigned char *dig = (unsigned char *)malloc(N), *vis = (unsigned char *)calloc(N, 1);
    uint64_t *q = (uint64_t *)malloc(N * sizeof(uint64_t)), qh = 0, qt = 0;
    uint64_t r0 = D % N;
    vis[r0] = 1; par[r0] = -1; dig[r0] = (unsigned char)D; q[qt++] = r0;
    while (!vis[0]) {
        uint64_t r = q[qh++];
        for (unsigned t = 0; t < 2 && !vis[0]; t++) {
            unsigned d = t ? D : 0;
            uint64_t s = (r * 10 + d) % N;
            if (vis[s]) continue;
            vis[s] = 1; par[s] = (int64_t)r; dig[s] = (unsigned char)d; q[qt++] = s;
        }
    }
    unsigned char *s = (unsigned char *)malloc(N + 1);
    uint64_t len = 0;
    for (int64_t r = 0; r >= 0; r = par[r]) s[len++] = dig[r];
    bn M = {0}, Dn = {0}, Q = {0};
    bn_set_u64(&M, 0);
    for (uint64_t i = len; i-- > 0;) { bn_mul_u32(&M, 10); bn_add_u64(&M, s[i]); }
    bn_set_u64(&Dn, N);
    bn_divmod(&Q, NULL, &M, &Dn);
    seq_t v = bn_to_seq(&Q);
    free(par); free(dig); free(vis); free(q); free(s);
    bn_free(&M); bn_free(&Dn); bn_free(&Q);
    return v;
}
