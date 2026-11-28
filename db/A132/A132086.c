/*
 * A132086  Record values in A132085.
 * https://oeis.org/A132086
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record value of A132085, where A132085(m) = number
 *            of chains of distinct parts with (u+1)^2 <= v. Computed via
 *            A132085(m) = #{prefix chains P (incl. empty) with
 *            sum(P)+(last(P)+1)^2 <= m}, then scanning m upward for records
 * Range:     u8 n <= 240, u16 n <= 2429, u32 n <= 2429, u64 n <= 2429,
 *            u128 n <= 2429, big any n
 * Validated: full, pass, 2429 terms through n = 2429 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *g_cnt;
static uint64_t g_M;

static void dfs_rec(uint64_t sum, uint64_t last) {
    uint64_t mn = (last + 1) * (last + 1);
    uint64_t thr = sum + mn;
    if (thr > g_M) return;
    g_cnt[thr]++;
    for (uint64_t u = mn; sum + u + (u + 1) * (u + 1) <= g_M; u++) {
        dfs_rec(sum + u, u);
    }
}

static uint32_t *g_rec = 0;
static uint64_t g_nrec = 0;
static uint64_t g_limit = 0;

static void build_records(uint64_t M) {
    g_M = M;
    g_cnt = (uint32_t *)calloc((size_t)(M + 2), sizeof(uint32_t));
    dfs_rec(0, 0);
    free(g_rec);
    g_rec = (uint32_t *)malloc(sizeof(uint32_t) * 65536);
    size_t cap = 65536;
    g_nrec = 0;
    uint64_t run = 0;
    uint32_t best = 0;
    for (uint64_t m = 1; m <= M; m++) {
        run += g_cnt[m];
        if (run > best) {
            best = (uint32_t)run;
            if (g_nrec == cap) {
                cap *= 2;
                g_rec = (uint32_t *)realloc(g_rec, sizeof(uint32_t) * cap);
            }
            g_rec[g_nrec++] = best;
        }
    }
    free(g_cnt);
    g_cnt = 0;
    g_limit = M;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (g_limit == 0) build_records(1u << 16);
    while (g_nrec < (uint64_t)n) build_records(g_limit * 4);
    return (seq_t)g_rec[n - 1];
}
