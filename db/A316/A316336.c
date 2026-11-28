/*
 * A316336  Numbers missing from A316334.
 * https://oeis.org/A316336
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not in A316334 (finite greedy
 *            knight walk, found by simulation)
 * Range:     u8 none, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static unsigned char *A316336_mark = NULL;
static unsigned long long A316336_maxv = 0;
static bool A316336_done = false;

static unsigned long long A316336_board(int64_t x, int64_t y)
{
    unsigned long long d = (unsigned long long)(x + y - 2);
    return d * (d + 1) / 2 + d + 2 - (unsigned long long)x;
}

static void A316336_build(void)
{
    static const int dx[8] = { 1, 2, 2, 1, -1, -2, -2, -1 };
    static const int dy[8] = { 2, 1, -1, -2, -2, -1, 1, 2 };
    size_t cap = 4096, len = 1;
    int64_t *xs = (int64_t *)malloc(cap * sizeof(int64_t));
    int64_t *ys = (int64_t *)malloc(cap * sizeof(int64_t));
    unsigned long long *vs = (unsigned long long *)malloc(cap * sizeof(unsigned long long));
    if (!xs || !ys || !vs) abort();
    xs[0] = 1; ys[0] = 1; vs[0] = 1;
    for (;;) {
        int64_t cx0 = xs[len - 1], cy0 = ys[len - 1];
        bool found = false;
        unsigned long long best = 0;
        int64_t bx = 0, by = 0;
        for (int i = 0; i < 8; ++i) {
            int64_t cx = cx0 + dx[i], cy = cy0 + dy[i];
            if (cx < 1 || cy < 1) continue;
            bool vis = false;
            for (size_t k = 0; k < len; ++k)
                if (xs[k] == cx && ys[k] == cy) { vis = true; break; }
            if (vis) continue;
            unsigned long long c = A316336_board(cx, cy);
            if (!found || c < best) { found = true; best = c; bx = cx; by = cy; }
        }
        if (!found) break;
        if (len >= cap) {
            cap *= 2;
            xs = (int64_t *)realloc(xs, cap * sizeof(int64_t));
            ys = (int64_t *)realloc(ys, cap * sizeof(int64_t));
            vs = (unsigned long long *)realloc(vs, cap * sizeof(unsigned long long));
            if (!xs || !ys || !vs) abort();
        }
        xs[len] = bx; ys[len] = by; vs[len] = best;
        ++len;
    }
    unsigned long long mx = 0;
    for (size_t k = 0; k < len; ++k)
        if (vs[k] - 1 > mx) mx = vs[k] - 1;
    A316336_maxv = mx;
    A316336_mark = (unsigned char *)calloc((size_t)mx + 2, 1);
    if (!A316336_mark) abort();
    for (size_t k = 0; k < len; ++k) A316336_mark[vs[k] - 1] = 1;
    free(xs); free(ys); free(vs);
    A316336_done = true;
}

seq_t a(idx_t n)
{
    if (!A316336_done) A316336_build();
    unsigned long long cnt = 0;
    unsigned long long target = (unsigned long long)n;
    for (unsigned long long x = 1; x <= A316336_maxv; ++x) {
        if (!A316336_mark[x]) {
            ++cnt;
            if (cnt == target) return (seq_t)x;
        }
    }
    return (seq_t)A316336_maxv + (seq_t)(target - cnt);
}
