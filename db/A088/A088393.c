/*
 * A088393  a(n)=A069523(n)/n.
 * https://oeis.org/A088393
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A069523(n)/n, where A069523(n) is the smallest multiple
 *            of n with digit sum 4 (0 if none). Computed by BFS over
 *            (remainder mod n, digit sum) states
 * Range:     u8 n <= 16, u16 n <= 46, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    int N = (int)n;
    if (N % 3 == 0) return 0;
    int S = N * 5;
    int *parent = (int *)malloc(sizeof(int) * (size_t)S);
    unsigned char *dig = (unsigned char *)malloc((size_t)S);
    bool *vis = (bool *)calloc((size_t)S, sizeof(bool));
    int *queue = (int *)malloc(sizeof(int) * (size_t)S);
    int qh = 0, qt = 0, found = -1;
    for (int d = 1; d <= 4 && found < 0; d++) {
        int st = (d % N) * 5 + d;
        if (!vis[st]) {
            vis[st] = true; parent[st] = -1; dig[st] = (unsigned char)d;
            queue[qt++] = st;
            if (st == 4) found = st;
        }
    }
    while (found < 0 && qh < qt) {
        int cur = queue[qh++];
        int r = cur / 5, s = cur % 5;
        for (int d = 0; d <= 4 - s; d++) {
            int nr = (r * 10 + d) % N, ns = s + d;
            int st = nr * 5 + ns;
            if (!vis[st]) {
                vis[st] = true; parent[st] = cur; dig[st] = (unsigned char)d;
                queue[qt++] = st;
                if (nr == 0 && ns == 4) { found = st; break; }
            }
        }
    }
    seq_t result = 0;
    if (found >= 0) {
        int len = 0;
        for (int c = found; c >= 0; c = parent[c]) len++;
        unsigned char *ds = (unsigned char *)malloc((size_t)len);
        int i = len;
        for (int c = found; c >= 0; c = parent[c]) ds[--i] = dig[c];
        seq_t m = 0;
        for (i = 0; i < len; i++) m = m * 10 + (seq_t)ds[i];
        result = m / (seq_t)n;
        free(ds);
    }
    free(parent); free(dig); free(vis); free(queue);
    return result;
}
