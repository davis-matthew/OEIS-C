/*
 * A369457  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A369456(i) = A369456(j) for all i, j >= 0.
 * https://oeis.org/A369457
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + number of distinct values among A369456(0..n) first
 *            seen before the first occurrence of A369456(n) (restricted
 *            growth transform of A369456, computed by hashing)
 * Range:     u8 n <= 163, u16 n <= 4771, u32 n <= 65537, u64 n <= 65537,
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

static uint64_t A369456_primes[72];
static int A369456_ready = 0;

static void A369456_init(void) {
    int count = 0;
    uint64_t c = 1;
    while (count < 72) {
        c++;
        bool pr = true;
        for (uint64_t d = 2; d * d <= c; d++) {
            if (c % d == 0) { pr = false; break; }
        }
        if (pr) A369456_primes[count++] = c;
    }
    A369456_ready = 1;
}

static seq_t A369456_a(idx_t n) {
    if (!A369456_ready) A369456_init();
    int ex[72];
    for (int k = 0; k < 72; k++) ex[k] = 0;
    idx_t m = n;
    int i = 0;
    while (m > 0) {
        if (m & 1) {
            ex[i]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    bool nondiv[72];
    for (int k = 0; k < 72; k++)
        nondiv[k] = ex[k] > 0 && ((uint64_t)ex[k] % A369456_primes[k]) != 0;

    seq_t result = 0;
    for (int k = 0; k < 72; k++) {
        if (!ex[k]) continue;
        uint64_t p = A369456_primes[k];
        if (nondiv[k]) {
            seq_t t = (seq_t)ex[k];
            for (int j = 0; j < 72; j++)
                if (j != k && nondiv[j]) t *= (seq_t)A369456_primes[j];
            result += t;
        } else {
            seq_t t = (seq_t)((uint64_t)ex[k] / p);
            for (int j = 0; j < 72; j++)
                if (nondiv[j]) t *= (seq_t)A369456_primes[j];
            result += t;
        }
    }
    return result;
}

#define RGS_BUCKETS 65521

static int rgs_heads[RGS_BUCKETS];
static int *rgs_next = 0;      /* per distinct value */
static seq_t *rgs_vals = 0;    /* distinct values */
static uint32_t *rgs_ids = 0;  /* id for each index */
static size_t rgs_done = 0;    /* number of indices computed */
static size_t rgs_distinct = 0;
static size_t rgs_cap_idx = 0;
static size_t rgs_cap_val = 0;
static int rgs_inited = 0;

seq_t a(idx_t n) {
    if (!rgs_inited) {
        for (int i = 0; i < RGS_BUCKETS; i++) rgs_heads[i] = -1;
        rgs_inited = 1;
    }
    size_t need = (size_t)n + 1;
    if (need > rgs_cap_idx) {
        size_t nc = need * 2 + 16;
        rgs_ids = (uint32_t *)realloc(rgs_ids, nc * sizeof(uint32_t));
        rgs_cap_idx = nc;
    }
    while (rgs_done < need) {
        idx_t k = (idx_t)rgs_done;
        seq_t v = A369456_a(k);
        int h = (int)(long long)(v % (seq_t)RGS_BUCKETS);
        int found = -1;
        for (int j = rgs_heads[h]; j >= 0; j = rgs_next[j]) {
            if (rgs_vals[j] == v) { found = j; break; }
        }
        if (found < 0) {
            if (rgs_distinct + 1 > rgs_cap_val) {
                size_t nc = rgs_cap_val * 2 + 64;
                rgs_vals = mem_resize(seq_t, rgs_vals, nc);
                rgs_next = (int *)realloc(rgs_next, nc * sizeof(int));
                rgs_cap_val = nc;
            }
            rgs_vals[rgs_distinct] = v;
            rgs_next[rgs_distinct] = rgs_heads[h];
            rgs_heads[h] = (int)rgs_distinct;
            found = (int)rgs_distinct;
            rgs_distinct++;
        }
        rgs_ids[rgs_done] = (uint32_t)found + 1;
        rgs_done++;
    }
    return (seq_t)rgs_ids[n];
}
