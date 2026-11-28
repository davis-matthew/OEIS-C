/*
 * A064208  Inverse of sequence A004486 considered as a permutation of the
 *          nonnegative integers.
 * https://oeis.org/A064208
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = m such that A004486(m) = n (inverse permutation);
 *            computed by finding m in [n-10, n+10] with A004486(m) = n, where
 *            A004486(m) = G(5,m) is the Wythoff Sprague-Grundy value via mex
 *            search
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A004486_WROWS 6

static int *A004486_G[A004486_WROWS];
static unsigned char *A004486_seen[A004486_WROWS];
static long long A004486_cap = 0;

static void A004486_build(long long N)
{
    int x;
    long long y, rowmex[A004486_WROWS];
    for (x = 0; x < A004486_WROWS; x++) {
        free(A004486_G[x]);
        free(A004486_seen[x]);
        A004486_G[x] = (int *)malloc((size_t)(N + 1) * sizeof(int));
        A004486_seen[x] = (unsigned char *)calloc((size_t)(N + 2 * A004486_WROWS + 16), 1);
        rowmex[x] = 0;
    }
    for (y = 0; y <= N; y++) {
        for (x = 0; x < A004486_WROWS; x++) {
            int e[2 * A004486_WROWS];
            int k = 0, i, j;
            long long v;
            for (i = 1; i <= x; i++)
                e[k++] = A004486_G[x - i][y];
            for (i = 1; i <= x && i <= y; i++)
                e[k++] = A004486_G[x - i][y - i];
            v = rowmex[x];
            for (;;) {
                bool hit = false;
                while (A004486_seen[x][v]) v++;
                for (j = 0; j < k; j++)
                    if ((long long)e[j] == v) { hit = true; break; }
                if (!hit) break;
                v++;
            }
            A004486_G[x][y] = (int)v;
            A004486_seen[x][v] = 1;
            while (A004486_seen[x][rowmex[x]]) rowmex[x]++;
        }
    }
    A004486_cap = N + 1;
}

static long long A004486_at(long long n)
{
    if (n >= A004486_cap) {
        long long N = n;
        if (N < 2 * A004486_cap) N = 2 * A004486_cap;
        if (N < 64) N = 64;
        A004486_build(N);
    }
    return (long long)A004486_G[5][n];
}

seq_t a(idx_t n)
{
    long long nn = (long long)n;
    long long lo = nn - 12, hi = nn + 12, m;
    if (lo < 0) lo = 0;
    for (m = lo; m <= hi; m++) {
        if (A004486_at(m) == nn)
            return (seq_t)m;
    }
    return (seq_t)0;
}
