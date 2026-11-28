/*
 * A317622  Numbers missing from A317620.
 * https://oeis.org/A317622
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not visited by the (2,4)-leaper
 *            walk of A317620 (simulate the walk until it is trapped, then
 *            skip the visited squares)
 * Range:     u8 n <= 191, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef uint64_t u64_t317622;

static u64_t317622 *A317622_vis = NULL;
static size_t A317622_len = 0;
static bool A317622_ready = false;

static int A317622_cmp(const void *x, const void *y)
{
    u64_t317622 p = *(const u64_t317622 *)x, q = *(const u64_t317622 *)y;
    return (p > q) - (p < q);
}

static int64_t A317622_layer(u64_t317622 n)
{
    int64_t r = 0;
    while ((u64_t317622)(2 * r + 1) * (u64_t317622)(2 * r + 1) < n) r++;
    return r;
}

static void A317622_coord(u64_t317622 n, int64_t *x, int64_t *y)
{
    if (n == 1) { *x = 0; *y = 0; return; }
    int64_t r = A317622_layer(n);
    u64_t317622 side = (u64_t317622)(2 * r);
    u64_t317622 mx = (u64_t317622)(2 * r + 1) * (u64_t317622)(2 * r + 1);
    u64_t317622 diff = mx - n;
    if (diff < side) { *x = r - (int64_t)diff; *y = -r; }
    else if (diff < 2 * side) { *x = -r; *y = -r + (int64_t)(diff - side); }
    else if (diff < 3 * side) { *x = -r + (int64_t)(diff - 2 * side); *y = r; }
    else { *x = r; *y = r - (int64_t)(diff - 3 * side); }
}

static u64_t317622 A317622_num(int64_t x, int64_t y)
{
    int64_t ax = x >= 0 ? x : -x, ay = y >= 0 ? y : -y;
    int64_t r = ax > ay ? ax : ay;
    if (r == 0) return 1;
    u64_t317622 side = (u64_t317622)(2 * r);
    u64_t317622 mx = (u64_t317622)(2 * r + 1) * (u64_t317622)(2 * r + 1);
    u64_t317622 diff;
    if (y == -r && x > -r) diff = (u64_t317622)(r - x);
    else if (x == -r) diff = side + (u64_t317622)(y + r);
    else if (y == r) diff = 2 * side + (u64_t317622)(x + r);
    else diff = 3 * side + (u64_t317622)(r - y);
    return mx - diff;
}

static void A317622_build(void)
{
    static const int mx_[8] = {2, 2, -2, -2, 4, 4, -4, -4};
    static const int my_[8] = {4, -4, 4, -4, 2, -2, 2, -2};
    size_t cap = 64;
    A317622_vis = (u64_t317622 *)malloc(cap * sizeof(u64_t317622));
    A317622_vis[0] = 1;
    A317622_len = 1;
    for (;;) {
        int64_t cx, cy;
        A317622_coord(A317622_vis[A317622_len - 1], &cx, &cy);
        u64_t317622 best = 0;
        bool found = false;
        for (int k = 0; k < 8; k++) {
            u64_t317622 cand = A317622_num(cx + mx_[k], cy + my_[k]);
            bool seen = false;
            for (size_t j = 0; j < A317622_len; j++)
                if (A317622_vis[j] == cand) { seen = true; break; }
            if (!seen && (!found || cand < best)) { best = cand; found = true; }
        }
        if (!found) break;
        if (A317622_len == cap) {
            cap *= 2;
            A317622_vis = (u64_t317622 *)realloc(A317622_vis, cap * sizeof(u64_t317622));
        }
        A317622_vis[A317622_len++] = best;
    }
    qsort(A317622_vis, A317622_len, sizeof(u64_t317622), A317622_cmp);
    A317622_ready = true;
}

seq_t a(idx_t n)
{
    if (!A317622_ready) A317622_build();
    u64_t317622 cand = (u64_t317622)n;
    for (size_t i = 0; i < A317622_len; i++) {
        if (A317622_vis[i] <= cand) cand++;
        else break;
    }
    return (seq_t)cand;
}
