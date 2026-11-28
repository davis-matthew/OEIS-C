/*
 * A217653  Triangular array read by rows: T(n,k) is the number of unlabeled
 *          simple graphs with n nodes that have exactly k isolated nodes,
 *          (n>=0, 0<=k<=n).
 * https://oeis.org/A217653
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A000088(n-k) - A000088(n-k-1) for k < n, T(n,n) = 1,
 *            where A000088(m) = Sum_{partitions lambda of m} 2^{e(lambda)} /
 *            z(lambda) (Polya counting of unlabeled graphs), e(lambda) =
 *            Sum_i [c_i*floor(i/2) + i*C(c_i,2)] + Sum_{i<j}
 *            c_i*c_j*gcd(i,j), z(lambda) = Prod_i i^{c_i} * c_i!. The sum
 *            is...
 * Range:     u8 n <= 27, u16 n <= 44, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int g_ps[128], g_pc[128];
static seq_t g_sum, g_oddfact;
static seq_t *g_pow2 = 0;
static long long g_pow2_n = 0;

static int gcd_small(int x, int y) {
    while (y) { int t = x % y; x = y; y = t; }
    return x;
}

/* x / d for odd d: exact quotient when it divides; otherwise modular inverse (wrapping types) */
static seq_t divodd(seq_t x, seq_t d) {
    seq_t q = x / d;
    if ((seq_t)(q * d) == x) return q;
    seq_t inv = d;
    for (int it = 0; it < 7; it++) {
        seq_t t = (seq_t)(d * inv);
        t = (seq_t)((seq_t)2 - t);
        inv = (seq_t)(inv * t);
    }
    return (seq_t)(x * inv);
}

static void ensure_pow2(long long e) {
    if (e < g_pow2_n) return;
    long long nn = e + 1;
    if (nn < 2 * g_pow2_n) nn = 2 * g_pow2_n;
    seq_t *p = mem_new(seq_t, (size_t)nn);
    p[0] = 1;
    for (long long i = 1; i < nn; i++) p[i] = (seq_t)(p[i - 1] * 2);
    if (g_pow2) mem_free(g_pow2);
    g_pow2 = p;
    g_pow2_n = nn;
}

static void leaf(int d) {
    long long e = 0, t = 0;
    seq_t o = 1;
    for (int a = 0; a < d; a++) {
        long long i = g_ps[a], c = g_pc[a];
        e += c * (i / 2) + (c * (c - 1) / 2) * i;
        for (int b = a + 1; b < d; b++)
            e += c * g_pc[b] * gcd_small(g_ps[a], g_ps[b]);
        long long ii = i, vi = 0;
        while ((ii & 1) == 0) { ii >>= 1; vi++; }
        t += c * vi;
        for (long long j = 0; j < c; j++) o = (seq_t)(o * (seq_t)ii);
        for (long long j = 2; j <= c; j++) {
            long long jj = j;
            while ((jj & 1) == 0) { jj >>= 1; t++; }
            o = (seq_t)(o * (seq_t)jj);
        }
    }
    long long ex = e - t;
    ensure_pow2(ex);
    g_sum += (seq_t)(g_pow2[ex] * divodd(g_oddfact, o));
}

static void dfs(int maxpart, int rem, int d) {
    if (rem == 0) { leaf(d); return; }
    for (int i = (maxpart < rem ? maxpart : rem); i >= 1; i--) {
        int maxc = rem / i;
        for (int c = 1; c <= maxc; c++) {
            g_ps[d] = i; g_pc[d] = c;
            dfs(i - 1, rem - i * c, d + 1);
        }
    }
}

static seq_t graphs(int m) {
    static seq_t cache[256];
    static bool have[256];
    if (m < 0) return 0;
    if (m == 0) return 1;
    if (have[m]) return cache[m];
    g_sum = 0;
    g_oddfact = 1;
    for (int j = 2; j <= m; j++) {
        int jj = j;
        while ((jj & 1) == 0) jj >>= 1;
        g_oddfact = (seq_t)(g_oddfact * (seq_t)jj);
    }
    dfs(m, m, 0);
    cache[m] = divodd(g_sum, g_oddfact);
    have[m] = true;
    return cache[m];
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    int m = (int)(r - k);
    if (m == 0) return 1;
    return (seq_t)(graphs(m) - graphs(m - 1));
}
