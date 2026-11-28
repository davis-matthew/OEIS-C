/*
 * A324779  South-West spoke of spiral in A274641.
 * https://oeis.org/A324779
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(-n,-n), where T is the greedy square spiral of A274641:
 *            the cells are filled in spiral order from the origin, and each
 *            cell gets the smallest nonnegative integer not already in its
 *            row, column, diagonal or antidiagonal. Computed by simulating
 *            the spiral out to radius n
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static int *G = NULL;
static long long GR = -1;
static long long GN = 0;

static void place(long long x, long long y, unsigned char *used, long long lim)
{
    long long R = GR, N = GN, t, v;
    memset(used, 0, (size_t)lim);
    for (t = -2 * R; t <= 2 * R; t++) {
        long long xs[4], ys[4];
        int k;
        xs[0] = t;     ys[0] = y;
        xs[1] = x;     ys[1] = t;
        xs[2] = x + t; ys[2] = y + t;
        xs[3] = x + t; ys[3] = y - t;
        for (k = 0; k < 4; k++) {
            long long cx = xs[k], cy = ys[k];
            if (cx < -R || cx > R || cy < -R || cy > R) continue;
            v = G[(cy + R) * N + (cx + R)];
            if (v >= 0 && v < lim) used[v] = 1;
        }
    }
    v = 0;
    while (v < lim && used[v]) v++;
    G[(y + R) * N + (x + R)] = (int)v;
}

static void build(long long R)
{
    long long N = 2 * R + 1, i, k, x, y;
    long long lim = 8 * R + 16;
    unsigned char *used;
    if (G) free(G);
    G = (int *)malloc((size_t)(N * N) * sizeof(int));
    for (i = 0; i < N * N; i++) G[i] = -1;
    GR = R;
    GN = N;
    used = (unsigned char *)malloc((size_t)lim);
    G[R * N + R] = 0;
    for (k = 1; k <= R; k++) {
        x = k;
        for (y = -k + 1; y <= k; y++) place(x, y, used, lim);
        y = k;
        for (x = k - 1; x >= -k; x--) place(x, y, used, lim);
        x = -k;
        for (y = k - 1; y >= -k; y--) place(x, y, used, lim);
        y = -k;
        for (x = -k + 1; x <= k; x++) place(x, y, used, lim);
    }
    free(used);
}

seq_t a(idx_t n)
{
    long long R = (long long)n;
    if (R > GR) build(R < 8 ? 8 : R);
    return (seq_t)G[(-R + GR) * GN + (-R + GR)];
}
