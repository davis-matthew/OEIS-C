/*
 * A182055  Bisection of A002854.
 * https://oeis.org/A182055
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of Euler graphs (all degrees even) on m=2n-1
 *            unlabeled nodes = number of two-graphs on 2n-1 nodes
 *            (A002854(2n-1)); computed by Burnside over cycle types: a(n) =
 *            (1/m!) * Sum_{partitions lambda of m} (m!/z_lambda) * 2^(#edge
 *            orbits - rank of even-degree constraints)
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 6, u64 n <= 8, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#define BL 16
typedef struct { uint32_t d[BL]; } bn_t;

static void bn_set1(bn_t *x) { memset(x, 0, sizeof(*x)); x->d[0] = 1; }
static void bn_mul(bn_t *x, uint32_t s) {
    uint64_t c = 0;
    for (int i = 0; i < BL; i++) { uint64_t t = (uint64_t)x->d[i] * s + c; x->d[i] = (uint32_t)t; c = t >> 32; }
}
static void bn_div(bn_t *x, uint32_t s) {
    uint64_t r = 0;
    for (int i = BL - 1; i >= 0; i--) { uint64_t t = (r << 32) | x->d[i]; x->d[i] = (uint32_t)(t / s); r = t % s; }
}
static void bn_shl(bn_t *x, int k) {
    int w = k / 32, b = k % 32;
    for (int i = BL - 1; i >= 0; i--) {
        uint64_t v = 0;
        if (i - w >= 0) {
            v = (uint64_t)x->d[i - w] << b;
            if (b && i - w - 1 >= 0) v |= (uint64_t)x->d[i - w - 1] >> (32 - b);
        }
        x->d[i] = (uint32_t)v;
    }
}
static void bn_add(bn_t *x, const bn_t *y) {
    uint64_t c = 0;
    for (int i = 0; i < BL; i++) { uint64_t t = (uint64_t)x->d[i] + y->d[i] + c; x->d[i] = (uint32_t)t; c = t >> 32; }
}

static int g_m;
static int g_parts[32];
static bn_t g_sum;

static void process(int np) {
    int m = g_m;
    int perm[32], cnt[32];
    int pos = 0;
    for (int i = 0; i <= m; i++) cnt[i] = 0;
    for (int p = 0; p < np; p++) {
        int c = g_parts[p];
        cnt[c]++;
        for (int j = 0; j < c; j++) perm[pos + j] = pos + (j + 1) % c;
        pos += c;
    }
    static int id[32][32];
    for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) id[i][j] = -1;
    int norb = 0;
    for (int u = 0; u < m; u++) for (int v = u + 1; v < m; v++) {
        if (id[u][v] >= 0) continue;
        int a = u, b = v;
        do {
            id[a][b] = norb; id[b][a] = norb;
            a = perm[a]; b = perm[b];
        } while (id[a][b] < 0);
        norb++;
    }
    uint64_t rows[32][6];
    for (int v = 0; v < m; v++) {
        for (int w = 0; w < 6; w++) rows[v][w] = 0;
        for (int w = 0; w < m; w++) if (w != v) {
            int o = id[v][w];
            rows[v][o >> 6] ^= (uint64_t)1 << (o & 63);
        }
    }
    int rank = 0;
    for (int col = 0; col < norb && rank < m; col++) {
        int piv = -1;
        for (int r = rank; r < m; r++) if ((rows[r][col >> 6] >> (col & 63)) & 1) { piv = r; break; }
        if (piv < 0) continue;
        for (int w = 0; w < 6; w++) { uint64_t t = rows[piv][w]; rows[piv][w] = rows[rank][w]; rows[rank][w] = t; }
        for (int r = 0; r < m; r++) if (r != rank && ((rows[r][col >> 6] >> (col & 63)) & 1))
            for (int w = 0; w < 6; w++) rows[r][w] ^= rows[rank][w];
        rank++;
    }
    int k = norb - rank;
    bn_t t;
    bn_set1(&t);
    for (int i = 2; i <= m; i++) bn_mul(&t, (uint32_t)i);
    for (int p = 0; p < np; p++) bn_div(&t, (uint32_t)g_parts[p]);
    for (int i = 1; i <= m; i++) for (int j = 2; j <= cnt[i]; j++) bn_div(&t, (uint32_t)j);
    bn_shl(&t, k);
    bn_add(&g_sum, &t);
}

static void gen(int rem, int maxp, int np) {
    if (rem == 0) { process(np); return; }
    for (int p = (rem < maxp ? rem : maxp); p >= 1; p--) {
        g_parts[np] = p;
        gen(rem - p, p, np + 1);
    }
}

seq_t a(idx_t n) {
    int m = (int)(2 * n - 1);
    if (m <= 1) return (seq_t)1;
    g_m = m;
    memset(&g_sum, 0, sizeof(g_sum));
    gen(m, m, 0);
    for (int i = 2; i <= m; i++) bn_div(&g_sum, (uint32_t)i);
    seq_t r = 0;
    for (int i = BL - 1; i >= 0; i--) {
        r = (r << 16) << 16;
        r = r + (seq_t)g_sum.d[i];
    }
    return r;
}
