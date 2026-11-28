/*
 * A263256  Transpose of array A263255.
 * https://oeis.org/A263256
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   sieve-based. parent(m) = m - d(m) (A049820); the trunk (A259934)
 *            is the path from 0 through the child of greatest subtree height;
 *            dist(m) = distance from m to the trunk. Array T(r,c) =
 *            A263255(c,r) = the (r+1)-th number m with dist(m) = c. a(n)
 *            reads T by antidiagonals: on antidiagonal k, positio...
 * Range:     u8 n <= 137, u16 n <= 5049, u32 n <= 5049, u64 n <= 5049,
 *            u128 n <= 5049, big any n
 * Validated: full, pass, 5050 terms through n = 5049 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static int *A263255_dist = 0;
static long long A263255_L = 0;

static void A263255_build(long long L)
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
    if (A263255_dist) free(A263255_dist);
    A263255_dist = dist;
    A263255_L = L;
}

seq_t a(idx_t n)
{
    unsigned long long k = 0;
    unsigned long long nn = (unsigned long long)n;
    long long target_dist, idx, L, m, cnt;
    while ((k + 1) * (k + 2) / 2 <= nn) k++;
    {
        unsigned long long pos = nn - k * (k + 1) / 2;
        idx = (long long)pos + 1;          /* 1-based index within distance class */
        target_dist = (long long)(k - pos); /* distance from trunk */
    }
    L = A263255_L ? A263255_L : 4096;
    for (;;) {
        if (A263255_L < L) A263255_build(L);
        cnt = 0;
        for (m = 0; m <= A263255_L / 4; m++) {
            if (A263255_dist[m] == target_dist) {
                cnt++;
                if (cnt == idx) return (seq_t)m;
            }
        }
        L = A263255_L * 2;
    }
}
