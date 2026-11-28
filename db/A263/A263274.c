/*
 * A263274  One-based column index to array A263255.
 * https://oeis.org/A263274
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1-based column of n in array A263255 (row r = numbers r
 *            edges from the trunk of the A049820 tree); computed by a sieve:
 *            a(n) = #{m <= n : dist(m) = dist(n)}, dist = distance to trunk
 * Range:     u8 n <= 2273, u16 n <= 10002, u32 n <= 10002, u64 n <= 10002,
 *            u128 n <= 10002, big any n
 * Validated: full, pass, 10003 terms through n = 10002 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static int *c_dist = 0;
static long long c_L = 0;

static void c_build(long long L)
{
    int *d = (int *)calloc((size_t)L + 1, sizeof(int));
    int *h = (int *)calloc((size_t)L + 1, sizeof(int));
    int *bc = (int *)calloc((size_t)L + 1, sizeof(int));
    char *tr = (char *)calloc((size_t)L + 1, 1);
    int *dist = (int *)calloc((size_t)L + 1, sizeof(int));
    long long i, j, m;
    for (i = 1; i <= L; i++)
        for (j = i; j <= L; j += i) d[j]++;
    for (m = L; m >= 1; m--) {
        long long p = m - d[m];
        if (bc[p] == 0 || h[m] + 1 > h[p]) {
            h[p] = h[m] + 1;
            bc[p] = (int)m;
        }
    }
    {
        long long t = 0;
        tr[0] = 1;
        while (bc[t] != 0) {
            t = bc[t];
            tr[t] = 1;
        }
    }
    dist[0] = 0;
    for (m = 1; m <= L; m++) {
        if (tr[m]) dist[m] = 0;
        else dist[m] = dist[m - d[m]] + 1;
    }
    free(d); free(h); free(bc); free(tr);
    if (c_dist) free(c_dist);
    c_dist = dist;
    c_L = L;
}

seq_t a(idx_t n)
{
    long long nn = (long long)n;
    long long L = 4096, m, cnt = 0;
    while (L / 4 < nn + 1) L *= 2;
    if (c_L < L) c_build(L);
    {
        int r = c_dist[nn];
        for (m = 0; m <= nn; m++)
            if (c_dist[m] == r) cnt++;
    }
    return (seq_t)cnt;
}
