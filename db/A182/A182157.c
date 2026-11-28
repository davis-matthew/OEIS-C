/*
 * A182157  The number of simple unlabelled graphs with n nodes having no
 *          components of size 1 or 2.
 * https://oeis.org/A182157
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = g(n) - g(n-1) - g(n-2) + g(n-3), where g = A000088
 *            (O.g.f. (1-x)*(1-x^2)*G(x)); g(n) = Sum_{partitions L of n}
 *            2^e(L)/z(L) (Polya/Burnside), g(0)=g(1)=1, g(2)=2
 * Range:     u8 n <= 6, u16 n <= 8, u32 n <= 11, u64 n <= 14, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef unsigned __int128 u128_t;

static u128_t BCt[36][36];
static u128_t FACt[36];
static bool tabs_ready = false;

static int parts_arr[64];
static int np_cnt;
static int Ncur;
static int vNcur;
static seq_t *P2cur;
static seq_t Sacc;

static void init_tabs(void) {
    if (tabs_ready) return;
    for (int i = 0; i < 36; i++) {
        BCt[i][0] = 1;
        for (int j = 1; j < 36; j++)
            BCt[i][j] = (i == 0) ? 0 : BCt[i - 1][j - 1] + BCt[i - 1][j];
    }
    FACt[0] = 1;
    for (int i = 1; i < 36; i++) FACt[i] = FACt[i - 1] * (u128_t)i;
    tabs_ready = true;
}

static int gcdi(int a, int b) {
    while (b) { int t = a % b; a = b; b = t; }
    return a;
}

static seq_t u128_to_seq(u128_t c) {
    uint64_t hi = (uint64_t)(c >> 64);
    uint64_t lo = (uint64_t)c;
    seq_t t = (seq_t)0;
    if (hi) {
        t = (seq_t)hi;
        for (int i = 0; i < 8; i++) t = (seq_t)(t * (seq_t)256);
    }
    t = (seq_t)(t + (seq_t)lo);
    return t;
}

static void leaf(void) {
    int e = 0;
    for (int i = 0; i < np_cnt; i++) {
        e += parts_arr[i] / 2;
        for (int j = i + 1; j < np_cnt; j++) e += gcdi(parts_arr[i], parts_arr[j]);
    }
    int r = Ncur;
    u128_t c = 1;
    int i = 0;
    while (i < np_cnt) {
        int k = parts_arr[i], m = 0;
        while (i < np_cnt && parts_arr[i] == k) { m++; i++; }
        c *= BCt[r][m * k];
        for (int j = 1; j <= m; j++) c *= BCt[j * k - 1][k - 1] * FACt[k - 1];
        r -= m * k;
    }
    int s = 0;
    while (((c >> s) & 1) == 0) s++;
    int ex = e + s - vNcur;
    seq_t t = u128_to_seq(c >> s);
    Sacc = (seq_t)(Sacc + (seq_t)(t * P2cur[ex]));
}

static void rec(int rem, int maxp) {
    if (rem == 0) { leaf(); return; }
    int top = rem < maxp ? rem : maxp;
    for (int k = top; k >= 1; k--) {
        parts_arr[np_cnt++] = k;
        rec(rem - k, k);
        np_cnt--;
    }
}

static seq_t graphs_count(int N) {
    init_tabs();
    Ncur = N;
    int v = 0;
    u128_t f = FACt[N];
    while (f && ((f >> v) & 1) == 0) v++;
    vNcur = v;
    u128_t modd = f >> v;
    int E = N * (N - 1) / 2;
    P2cur = mem_new(seq_t, (size_t)E + 2);
    P2cur[0] = (seq_t)1;
    for (int i = 1; i <= E + 1; i++) P2cur[i] = (seq_t)(P2cur[i - 1] * (seq_t)2);
    Sacc = (seq_t)0;
    np_cnt = 0;
    rec(N, N);
    mem_free(P2cur);
    seq_t m = u128_to_seq(modd);
    seq_t wr = (seq_t)0;
    wr = (seq_t)(wr - (seq_t)1);
    bool wraps = wr > (seq_t)0;
    seq_t g;
    if (wraps) {
        seq_t x = m;
        for (int it = 0; it < 9; it++)
            x = (seq_t)(x * (seq_t)((seq_t)2 - (seq_t)(m * x)));
        g = (seq_t)(Sacc * x);
    } else {
        g = Sacc / m;
    }
    return g;
}

seq_t a(idx_t n) {
    int N = (int)n;
    seq_t g0 = graphs_count(N);
    seq_t g1 = graphs_count(N - 1);
    seq_t g2 = graphs_count(N - 2);
    seq_t g3 = graphs_count(N - 3);
    seq_t plus = (seq_t)(g0 + g3);
    seq_t minus = (seq_t)(g1 + g2);
    return (seq_t)(plus - minus);
}
