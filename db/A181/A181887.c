/*
 * A181887  a(0) = 0, and for n > 0, a(n) = A002956(n) - A000041(n).
 * https://oeis.org/A181887
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0, a(n) = A002956(n) - A000041(n) for n > 0; A002956 by
 *            DFS search over zero-sum-free multisets, A000041 by Euler's
 *            pentagonal recurrence
 * Range:     u8 n <= 10, u16 n <= 26, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 36 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static int a2956_N, a2956_W;
static uint64_t *a2956_buf;
static uint64_t a2956_cnt;

static void a2956_rot(const uint64_t *R, uint64_t *out, int x)
{
    int W = a2956_W, N = a2956_N, i;
    int ws = x / 64, bs = x % 64;
    int y = N - x;
    int ws2 = y / 64, bs2 = y % 64;
    for (i = 0; i < W; i++) {
        uint64_t v = 0;
        int j = i - ws;
        if (j >= 0) v |= R[j] << bs;
        if (bs && j - 1 >= 0) v |= R[j - 1] >> (64 - bs);
        j = i + ws2;
        if (j < W) v |= R[j] >> bs2;
        if (bs2 && j + 1 < W) v |= R[j + 1] << (64 - bs2);
        out[i] = v;
    }
    if (N % 64) out[W - 1] &= (((uint64_t)1) << (N % 64)) - 1;
}

static void a2956_dfs(int depth, int last, int sigma)
{
    int N = a2956_N, W = a2956_W, x, i;
    uint64_t *R = a2956_buf + (size_t)depth * W;
    uint64_t *R2 = a2956_buf + (size_t)(depth + 1) * W;
    for (x = last; x < N; x++) {
        int nx = N - x;
        int s2, g;
        if ((R[nx / 64] >> (nx % 64)) & 1) continue;
        a2956_rot(R, R2, x);
        for (i = 0; i < W; i++) R2[i] |= R[i];
        s2 = (sigma + x) % N;
        g = (N - s2) % N;
        if (g >= x) a2956_cnt++;
        a2956_dfs(depth + 1, x, s2);
    }
}

static uint64_t a2956_compute(int n)
{
    uint64_t r;
    a2956_N = n;
    a2956_W = (n + 63) / 64;
    a2956_buf = (uint64_t *)calloc((size_t)(n + 2) * a2956_W, sizeof(uint64_t));
    a2956_buf[0] = 1;
    a2956_cnt = 0;
    a2956_dfs(0, 1, 0);
    free(a2956_buf);
    a2956_buf = NULL;
    r = a2956_cnt + 1;
    return r;
}

static uint64_t *a2956_memo = NULL;
static idx_t a2956_memolen = 0;

static seq_t A002956_a(idx_t n)
{
    uint64_t c;
    seq_t r;
    uint32_t hi, lo;
    if (n < 1) return 0;
    if (n >= a2956_memolen) {
        idx_t newlen = n + 1, i;
        uint64_t *p = (uint64_t *)realloc(a2956_memo, (size_t)newlen * sizeof(uint64_t));
        if (!p) return 0;
        for (i = a2956_memolen; i < newlen; i++) p[i] = 0;
        a2956_memo = p;
        a2956_memolen = newlen;
    }
    if (a2956_memo[n] == 0) a2956_memo[n] = a2956_compute((int)n);
    c = a2956_memo[n];
    hi = (uint32_t)(c >> 32);
    lo = (uint32_t)(c & 0xFFFFFFFFu);
    if (hi == 0) return (seq_t)lo;
    r = (seq_t)hi;
    r <<= 32;
    r += (seq_t)lo;
    return r;
}

static seq_t A000041_a(idx_t n)
{
    size_t need = (size_t)n + 1, m, k;
    seq_t *p = mem_new(seq_t, need);
    seq_t res;
    p[0] = 1;
    for (m = 1; m < need; m++) {
        seq_t pos = 0, neg = 0;
        for (k = 1;; k++) {
            size_t g1 = k * (3 * k - 1) / 2;
            size_t g2 = k * (3 * k + 1) / 2;
            if (g1 > m) break;
            if (k & 1) {
                pos += p[m - g1];
                if (g2 <= m) pos += p[m - g2];
            } else {
                neg += p[m - g1];
                if (g2 <= m) neg += p[m - g2];
            }
        }
        p[m] = pos - neg;
    }
    res = p[need - 1];
    mem_free(p);
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    return A002956_a(n) - A000041_a(n);
}
