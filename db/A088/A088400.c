/*
 * A088400  a(n)=A069530(n)/n.
 * https://oeis.org/A088400
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A069530(n)/n, where A069530(n) is the smallest multiple
 *            of n with digit sum 11 (0 if none), so a(n) = 0 when none
 *            exists. Computed by BFS over (n mod, digit sum) states
 * Range:     u8 n <= 220, u16 n <= 1110, u32 n <= 1110, u64 n <= 1110,
 *            u128 n <= 1110, big any n
 * Validated: full, pass, 1110 terms through n = 1110 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n % 3 == 0) return (seq_t)0;
    long long N = (long long)n;
    long long total = N * 12;
    int *par = (int *)malloc(sizeof(int) * (size_t)total);
    unsigned char *dg = (unsigned char *)malloc((size_t)total);
    unsigned char *vis = (unsigned char *)calloc((size_t)total, 1);
    int *q = (int *)malloc(sizeof(int) * (size_t)total);
    long long head = 0, tail = 0;
    long long target = -1;
    long long tid = 0 * 12 + 11;
    for (int d = 1; d <= 9 && target < 0; d++) {
        long long r = d % N;
        long long id = r * 12 + d;
        if (!vis[id]) {
            vis[id] = 1; par[id] = -1; dg[id] = (unsigned char)d;
            q[tail++] = (int)id;
            if (id == tid) target = id;
        }
    }
    while (target < 0 && head < tail) {
        int cur = q[head++];
        long long r = cur / 12, s = cur % 12;
        for (int d = 0; d <= 9; d++) {
            long long ns = s + d;
            if (ns > 11) break;
            long long nr = (r * 10 + d) % N;
            long long id = nr * 12 + ns;
            if (vis[id]) continue;
            vis[id] = 1; par[id] = cur; dg[id] = (unsigned char)d;
            q[tail++] = (int)id;
            if (id == tid) { target = id; break; }
        }
    }
    seq_t res = (seq_t)0;
    if (target >= 0) {
        long long len = 0;
        for (long long c = target; c >= 0; c = par[c]) len++;
        unsigned char *digs = (unsigned char *)malloc((size_t)len);
        long long i = len;
        for (long long c = target; c >= 0; c = par[c]) digs[--i] = dg[c];
        long long rem = 0;
        for (i = 0; i < len; i++) {
            long long cur = rem * 10 + digs[i];
            long long qd = cur / N;
            rem = cur % N;
            res = res * 10 + (seq_t)qd;
        }
        free(digs);
    }
    free(par); free(dg); free(vis); free(q);
    return res;
}
