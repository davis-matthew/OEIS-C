/*
 * A348255  Records in A348249.
 * https://oeis.org/A348255
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = k-th record (strict left-to-right maximum) of A348249;
 *            computed by simulating A307720 and scanning A348249(1),
 *            A348249(2),
 * Range:     u8 n <= 13, u16 n <= 20, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *q_cnt = NULL;
static size_t q_ccap = 0;
static uint64_t *q_first = NULL;
static uint64_t *q_last = NULL;
static size_t q_lim = 0;
static uint64_t *q_ptr = NULL;
static size_t q_pcap = 0;
static uint64_t q_pairs = 0;
static uint64_t q_prev = 1;
static int q_init = 0;

static void q_grow_c(size_t need)
{
    size_t nc = q_ccap ? q_ccap : 1024;
    while (nc <= need) nc <<= 1;
    if (nc == q_ccap) return;
    q_cnt = (uint32_t *)realloc(q_cnt, nc * sizeof(uint32_t));
    memset(q_cnt + q_ccap, 0, (nc - q_ccap) * sizeof(uint32_t));
    q_ccap = nc;
}

static void q_grow_p(size_t need)
{
    size_t nc = q_pcap ? q_pcap : 1024;
    size_t i;
    while (nc <= need) nc <<= 1;
    if (nc == q_pcap) return;
    q_ptr = (uint64_t *)realloc(q_ptr, nc * sizeof(uint64_t));
    for (i = q_pcap; i < nc; ++i) q_ptr[i] = 1;
    q_pcap = nc;
}

static void q_reset(size_t lim)
{
    free(q_cnt); free(q_first); free(q_last); free(q_ptr);
    q_cnt = NULL; q_ccap = 0;
    q_ptr = NULL; q_pcap = 0;
    q_lim = lim;
    q_first = (uint64_t *)calloc(lim + 1, sizeof(uint64_t));
    q_last = (uint64_t *)calloc(lim + 1, sizeof(uint64_t));
    q_grow_c(4 * lim + 16);
    q_grow_p(lim + 16);
    q_pairs = 0;
    q_prev = 1;
    q_init = 1;
}

static uint64_t q_findptr(uint64_t v)
{
    uint64_t x, p;
    if (v >= q_pcap) q_grow_p((size_t)v);
    x = q_ptr[v];
    for (;;) {
        p = v * x;
        if (p >= q_ccap) q_grow_c((size_t)p);
        if ((uint64_t)q_cnt[p] < p) break;
        x++;
    }
    q_ptr[v] = x;
    return x;
}

static void q_rec(uint64_t p, uint64_t k)
{
    if (q_cnt[p] == 0 && p <= q_lim) q_first[p] = q_pairs + 1;
    q_cnt[p] += (uint32_t)k;
    q_pairs += k;
    if ((uint64_t)q_cnt[p] == p && p <= q_lim) q_last[p] = q_pairs;
}

static uint64_t A348249_a(uint64_t nn)
{
    if (nn == 0) return 0;
    if (!q_init || nn > q_lim) {
        size_t lim = 2 * (size_t)nn;
        if (lim < 65536) lim = 65536;
        q_reset(lim);
    }
    while ((uint64_t)q_cnt[nn] < nn) {
        uint64_t v = q_prev;
        uint64_t x = q_findptr(v);
        uint64_t p = v * x;
        q_rec(p, 1);
        q_prev = x;
        if ((uint64_t)q_cnt[p] < p) {
            uint64_t y = q_findptr(x);
            if (y == v) {
                uint64_t r = p - (uint64_t)q_cnt[p];
                q_rec(p, r);
                if (r & 1) q_prev = v;
            }
        }
    }
    return q_last[nn] - q_first[nn] + 1;
}

#define Q_MAXREC 256
static seq_t q_recs[Q_MAXREC];
static size_t q_nrec = 0;
static uint64_t q_next = 1;
static uint64_t q_max = 0;

seq_t a(idx_t n)
{
    size_t k = (size_t)n;
    if (k == 0) return (seq_t)0;
    if (k > Q_MAXREC) k = Q_MAXREC;
    while (q_nrec < k) {
        uint64_t v = A348249_a(q_next++);
        if (v > q_max) {
            q_max = v;
            q_recs[q_nrec++] = (seq_t)v;
        }
    }
    return q_recs[k - 1];
}
