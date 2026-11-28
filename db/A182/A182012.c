/*
 * A182012  Number of graphs on 2n unlabeled nodes all having odd degree.
 * https://oeis.org/A182012
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A002854(2n); count unlabeled even-degree graphs on N=2n
 *            nodes by Burnside over cycle types: a(n) = (1/N!) *
 *            sum_{partitions L of N} (N!/z_L) * 2^(E(L) - rank_GF2(L)),
 *            computed with an internal exact bignum
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 6, u64 n <= 8, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static int g_N, g_L;
static uint32_t *g_acc, *g_fact, *g_tmp;
static int g_parts[80];

static int gcd_int(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

static void big_div_small(uint32_t *x, uint32_t d) {
    uint64_t rem = 0;
    for (int i = g_L - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | x[i];
        x[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static void big_mul_small(uint32_t *x, uint32_t m) {
    uint64_t carry = 0;
    for (int i = 0; i < g_L; i++) {
        uint64_t cur = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
}

static void big_add_shift(uint32_t *acc, const uint32_t *x, int sh) {
    int ws = sh / 32, bs = sh % 32;
    uint64_t carry = 0;
    for (int i = 0; i + ws < g_L; i++) {
        uint64_t v = (uint64_t)x[i] << bs;
        uint64_t s = (uint64_t)acc[i + ws] + (v & 0xffffffffULL) + carry;
        acc[i + ws] = (uint32_t)s;
        carry = (s >> 32) + (v >> 32);
    }
}

static void leaf(int r) {
    int N = g_N;
    uint64_t basis[64];
    int rank = 0;
    long long k = 0;
    /* insert column into XOR basis */
    #define INSERT_COL(colv) do { \
        uint64_t c_ = (colv); \
        for (int bi_ = 0; bi_ < rank && c_; bi_++) { \
            uint64_t t_ = c_ ^ basis[bi_]; \
            if (t_ < c_) c_ = t_; \
        } \
        if (c_) { \
            basis[rank++] = c_; \
            for (int x_ = rank - 1; x_ > 0 && basis[x_] > basis[x_ - 1]; x_--) { \
                uint64_t tt_ = basis[x_]; basis[x_] = basis[x_ - 1]; basis[x_ - 1] = tt_; \
            } \
        } \
    } while (0)
    for (int a = 0; a < r; a++) {
        int c = g_parts[a];
        k += c / 2;
        if (c % 2 == 0) { INSERT_COL((uint64_t)1 << a); }
        for (int b = a + 1; b < r; b++) {
            int q = g_parts[b], g = gcd_int(c, q);
            k += g;
            uint64_t col = 0;
            if ((q / g) & 1) col |= (uint64_t)1 << a;
            if (((c) / g) & 1) col |= (uint64_t)1 << b;
            INSERT_COL(col);
        }
    }
    /* class size N!/z */
    memcpy(g_tmp, g_fact, sizeof(uint32_t) * g_L);
    int i = 0;
    while (i < r) {
        int j = i;
        while (j < r && g_parts[j] == g_parts[i]) j++;
        int m = j - i;
        for (int t = 1; t <= m; t++) {
            big_div_small(g_tmp, (uint32_t)g_parts[i]);
            big_div_small(g_tmp, (uint32_t)t);
        }
        i = j;
    }
    (void)N;
    big_add_shift(g_acc, g_tmp, (int)(k - rank));
}

static void gen(int rem, int maxp, int depth) {
    if (rem == 0) { leaf(depth); return; }
    for (int p = (rem < maxp ? rem : maxp); p >= 1; p--) {
        g_parts[depth] = p;
        gen(rem - p, p, depth + 1);
    }
}

seq_t a(idx_t n) {
    int N = (int)(2 * n);
    g_N = N;
    g_L = (N * (N - 1) / 2 + 7 * N + 64) / 32 + 2;
    g_acc = (uint32_t *)calloc(g_L, sizeof(uint32_t));
    g_fact = (uint32_t *)calloc(g_L, sizeof(uint32_t));
    g_tmp = (uint32_t *)calloc(g_L, sizeof(uint32_t));
    g_fact[0] = 1;
    for (int i = 2; i <= N; i++) big_mul_small(g_fact, (uint32_t)i);
    gen(N, N, 0);
    for (int i = 2; i <= N; i++) big_div_small(g_acc, (uint32_t)i);
    seq_t r = 0;
    for (int i = g_L - 1; i >= 0; i--) {
        for (int b = 0; b < 32; b++) r = r + r;
        r += (seq_t)g_acc[i];
    }
    free(g_acc); free(g_fact); free(g_tmp);
    return r;
}
