/*
 * A324346  Lexicographically earliest positive sequence such that a(i) = a(j)
 *          => A005811(i) = A005811(j) and A324055(i) = A324055(j), for all i,
 *          j >= 0.
 * https://oeis.org/A324346
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A005811(n), A324055(n)]; computed by scanning n = 0,1,2,... and
 *            numbering distinct pairs in order of first appearance (a(0)=1)
 * Range:     u8 n <= 103, u16 n <= 919, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A324055_a(idx_t n)
{
    int e[72];
    uint64_t pr[72];
    int cnt = 0;
    for (uint64_t c = 2; cnt < 72; ++c) {
        bool ok = true;
        for (int j = 0; j < cnt && pr[j] * pr[j] <= c; ++j)
            if (c % pr[j] == 0) { ok = false; break; }
        if (ok) pr[cnt++] = c;
    }
    for (int i = 0; i < 72; ++i) e[i] = 0;

    idx_t k = n;
    int i = 0;
    while (k > 0) {
        if (k & 1) {
            e[i]++;
            k = (k - 1) / 2;
        } else {
            k /= 2;
            i++;
        }
    }

    seq_t m = 1, sg = 1;
    for (int j = 0; j <= i && j < 72; ++j) {
        if (e[j] == 0) continue;
        seq_t p = (seq_t)pr[j];
        seq_t pw = 1, s = 1;
        for (int t = 0; t < e[j]; ++t) {
            pw *= p;
            s += pw;
        }
        m *= pw;
        sg *= s;
    }
    return (seq_t)2 * m - sg;
}

static int A005811_runs(idx_t n)
{
    idx_t g = n ^ (n >> 1);
    int c = 0;
    while (g > 0) { c += (int)(g & 1); g >>= 1; }
    return c;
}

static idx_t st_done = 0;
static idx_t st_cap = 0;
static idx_t st_distinct = 0;
static seq_t *st_def = 0;
static unsigned char *st_runs = 0;
static uint32_t *st_res = 0;
static seq_t *st_defbuf_unused = 0;

seq_t a(idx_t n)
{
    if (n >= st_done) {
        idx_t need = n + 1;
        if (need > st_cap) {
            idx_t nc = st_cap ? st_cap : 1024;
            while (nc < need) nc *= 2;
            seq_t *nd = mem_new(seq_t, (size_t)nc);
            unsigned char *nr = (unsigned char *)malloc((size_t)nc);
            uint32_t *ns = (uint32_t *)malloc((size_t)nc * sizeof(uint32_t));
            for (idx_t i = 0; i < st_distinct; ++i) {
                nd[i] = st_def[i];
                nr[i] = st_runs[i];
            }
            for (idx_t i = 0; i < st_done; ++i) ns[i] = st_res[i];
            if (st_def) mem_free(st_def);
            if (st_runs) free(st_runs);
            if (st_res) free(st_res);
            st_def = nd; st_runs = nr; st_res = ns; st_cap = nc;
        }
        for (idx_t m = st_done; m <= n; ++m) {
            int r = A005811_runs(m);
            seq_t d = A324055_a(m);
            idx_t found = st_distinct;
            for (idx_t i = 0; i < st_distinct; ++i) {
                if (st_runs[i] == (unsigned char)r && st_def[i] == d) { found = i; break; }
            }
            if (found == st_distinct) {
                st_def[found] = d;
                st_runs[found] = (unsigned char)r;
                st_distinct++;
            }
            st_res[m] = (uint32_t)(found + 1);
        }
        st_done = n + 1;
    }
    return (seq_t)st_res[n];
}
