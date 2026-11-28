/*
 * A305392  First differences of A140100.
 * https://oeis.org/A305392
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A140100(n+1) - A140100(n); A140100 is built by a greedy
 *            complementary search (X(n) = smallest unused integer, Y(n) =
 *            least unused Y > X with Y-X not among earlier differences or
 *            sums)
 * Range:     u8 n <= 49999, u16 n <= 49999, u32 n <= 49999, u64 n <= 49999,
 *            u128 n <= 49999, big any n
 * Validated: full, pass, 49999 terms through n = 49999 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static idx_t d_current_n = 0;
static seq_t *d_X = NULL;
static seq_t *d_Y = NULL;
static size_t d_xy_cap = 0;
static idx_t d_minx = 1;

static unsigned char *d_used = NULL;
static size_t d_used_cap = 0;
static unsigned char *d_diff = NULL;
static size_t d_diff_cap = 0;
static unsigned char *d_sum = NULL;
static size_t d_sum_cap = 0;

static void d_ensure_arr(unsigned char **arr, size_t *cap, size_t need) {
    if (need < *cap) return;
    size_t newcap = (*cap == 0) ? 64 : *cap << 1;
    while (newcap <= need) newcap <<= 1;
    unsigned char *tmp = (unsigned char *)realloc(*arr, newcap);
    if (!tmp) abort();
    memset(tmp + *cap, 0, newcap - *cap);
    *arr = tmp;
    *cap = newcap;
}

static void d_ensure_xy(idx_t n) {
    if ((idx_t)d_xy_cap >= n) return;
    size_t newcap = (d_xy_cap == 0) ? 64 : d_xy_cap << 1;
    while (newcap < (size_t)n) newcap <<= 1;
    seq_t *t = mem_resize(seq_t, d_X, newcap);
    if (!t) abort();
    d_X = t;
    t = mem_resize(seq_t, d_Y, newcap);
    if (!t) abort();
    d_Y = t;
    d_xy_cap = newcap;
}

static void d_build(idx_t n) {
    if (d_current_n == 0) {
        d_ensure_xy(1);
        d_X[0] = (seq_t)1;
        d_Y[0] = (seq_t)2;
        d_current_n = 1;
        d_ensure_arr(&d_used, &d_used_cap, 3);
        d_ensure_arr(&d_diff, &d_diff_cap, 3);
        d_ensure_arr(&d_sum, &d_sum_cap, 4);
        d_used[1] = d_used[2] = 1;
        d_diff[1] = 1;
        d_sum[3] = 1;
    }
    while (d_current_n < n) {
        idx_t x = d_minx;
        for (;;) {
            d_ensure_arr(&d_used, &d_used_cap, (size_t)x);
            if (!d_used[x]) break;
            ++x;
        }
        d_minx = x;
        idx_t y = x + 1;
        for (;;) {
            d_ensure_arr(&d_used, &d_used_cap, (size_t)y);
            if (d_used[y]) { ++y; continue; }
            idx_t d = y - x;
            idx_t s = y + x;
            d_ensure_arr(&d_diff, &d_diff_cap, (size_t)d);
            d_ensure_arr(&d_sum, &d_sum_cap, (size_t)s);
            if (d_diff[d] || d_sum[d]) { ++y; continue; }
            d_used[x] = d_used[y] = 1;
            d_diff[d] = 1;
            d_sum[s] = 1;
            d_ensure_xy(d_current_n + 1);
            d_X[d_current_n] = (seq_t)x;
            d_Y[d_current_n] = (seq_t)y;
            ++d_current_n;
            break;
        }
    }
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    d_build(n + 1);
    return d_X[n] - d_X[n - 1];
}
