/*
 * A362136  First differences of A362135.
 * https://oeis.org/A362136
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A362135(n+1) - A362135(n), i.e. the length of the n-th
 *            maximal strictly increasing run of A360179. A360179 is simulated
 *            directly: a(1) = 1; if a(k-1) is novel then a(k) = d(a(k-1)),
 *            else a(k) = a(k-1) + d(u), where u is the smallest unstarred
 *            earlier term, which is then starred
 * Range:     u8 n <= 1092, u16 n <= 47545, u32 n <= 47545, u64 n <= 47545,
 *            u128 n <= 47545, big any n
 * Validated: full, pass, 47545 terms through n = 47545 (2026-11-26)
 * Helpers:   ctz_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "../utils/ctz_u64.h"

static uint64_t  A362136_V = 0;        /* capacity in values (multiple of 4096) */
static uint8_t  *A362136_seen = NULL;
static uint32_t *A362136_cnt = NULL;   /* unstarred multiplicity per value */
static uint32_t *A362136_d = NULL;     /* divisor counts */
static uint64_t *A362136_L0 = NULL;    /* bit per value: cnt > 0 */
static uint64_t *A362136_L1 = NULL;    /* bit per L0 word: word nonzero */

static void *A362136_regrow(void *p, size_t oldbytes, size_t newbytes)
{
    void *q = realloc(p, newbytes);
    memset((char *)q + oldbytes, 0, newbytes - oldbytes);
    return q;
}

static void A362136_ensure(uint64_t v)
{
    if (v < A362136_V) return;
    uint64_t nv = A362136_V ? A362136_V : 65536;
    while (nv <= v) nv *= 2;
    uint64_t ov = A362136_V;
    A362136_seen = (uint8_t *)A362136_regrow(A362136_seen, ov, nv);
    A362136_cnt = (uint32_t *)A362136_regrow(A362136_cnt, ov * 4, nv * 4);
    A362136_L0 = (uint64_t *)A362136_regrow(A362136_L0, (ov / 64) * 8, (nv / 64) * 8);
    A362136_L1 = (uint64_t *)A362136_regrow(A362136_L1, (ov / 4096) * 8, (nv / 4096) * 8);
    free(A362136_d);
    A362136_d = (uint32_t *)calloc(nv, sizeof(uint32_t));
    for (uint64_t i = 1; i < nv; ++i)
        for (uint64_t j = i; j < nv; j += i)
            A362136_d[j]++;
    A362136_V = nv;
}

static void A362136_setbit(uint64_t v)
{
    A362136_L0[v >> 6] |= (uint64_t)1 << (v & 63);
    A362136_L1[v >> 12] |= (uint64_t)1 << ((v >> 6) & 63);
}

static void A362136_clrbit(uint64_t v)
{
    A362136_L0[v >> 6] &= ~((uint64_t)1 << (v & 63));
    if (A362136_L0[v >> 6] == 0)
        A362136_L1[v >> 12] &= ~((uint64_t)1 << ((v >> 6) & 63));
}

/* smallest value >= v with cnt > 0; returns 0 if none */
static uint64_t A362136_next(uint64_t v)
{
    uint64_t nw = A362136_V / 64, n1 = A362136_V / 4096;
    uint64_t w = v >> 6;
    if (w >= nw) return 0;
    uint64_t m = A362136_L0[w] & (~(uint64_t)0 << (v & 63));
    if (m) return w * 64 + (uint64_t)ctz_u64(m);
    uint64_t idx = w + 1;
    if (idx >= nw) return 0;
    uint64_t j1 = idx >> 6;
    uint64_t mm = A362136_L1[j1] & (~(uint64_t)0 << (idx & 63));
    while (!mm) {
        ++j1;
        if (j1 >= n1) return 0;
        mm = A362136_L1[j1];
    }
    uint64_t j = j1 * 64 + (uint64_t)ctz_u64(mm);
    return j * 64 + (uint64_t)ctz_u64(A362136_L0[j]);
}

seq_t a(idx_t n)
{
    static uint32_t *runs = NULL;
    static size_t runs_cap = 0, nruns = 0;
    static uint64_t last = 0;
    static uint32_t runlen = 0;
    static bool init = false;

    if (!init) {
        init = true;
        A362136_ensure(16);
        /* a(1) = 1 enters the pool; a(2) = 1 */
        A362136_seen[1] = 1;
        A362136_cnt[1] = 1;
        A362136_setbit(1);
        runs_cap = 1024;
        runs = (uint32_t *)malloc(runs_cap * sizeof(uint32_t));
        runs[0] = 1;
        nruns = 1;
        runlen = 1;
        last = 1;
    }

    while (nruns < (size_t)n) {
        uint64_t prev = last;
        A362136_ensure(prev);
        uint64_t x;
        if (!A362136_seen[prev]) {
            x = A362136_d[prev];
        } else {
            uint64_t u = A362136_next(1);
            if (--A362136_cnt[u] == 0) A362136_clrbit(u);
            x = prev + A362136_d[u];
        }
        A362136_seen[prev] = 1;
        if (A362136_cnt[prev]++ == 0) A362136_setbit(prev);

        if (x > prev) {
            runlen++;
        } else {
            if (nruns >= runs_cap) {
                runs_cap *= 2;
                runs = (uint32_t *)realloc(runs, runs_cap * sizeof(uint32_t));
            }
            runs[nruns++] = runlen;
            runlen = 1;
        }
        last = x;
    }
    return (seq_t)runs[(size_t)n - 1];
}
