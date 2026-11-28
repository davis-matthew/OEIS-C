/*
 * A366802  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A366801(i) = A366801(j) for all i, j >= 0, where A366801 is
 *          arithmetic derivative without its inherited divisor applied to the
 *          Doudna sequence.
 * https://oeis.org/A366802
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of A366801: a(n) = 1 +
 *            (number of distinct values among A366801(0..n-1) first seen
 *            before the first occurrence of A366801(n)); computed
 *            incrementally with a cache
 * Range:     u8 n <= 145, u16 n <= 4433, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A366801_val(idx_t n)
{
    static unsigned pr[80];
    static int init = 0;
    unsigned e[80];
    if (!init) {
        int np = 0;
        for (unsigned c = 2; np < 80; ++c) {
            int ok = 1;
            for (int j = 0; j < np && pr[j] * pr[j] <= c; ++j)
                if (c % pr[j] == 0) { ok = 0; break; }
            if (ok) pr[np++] = c;
        }
        init = 1;
    }
    for (int j = 0; j < 80; ++j) e[j] = 0;
    idx_t m = n;
    int i = 0;
    while (m > 0 && i < 80) {
        if (m & 1) {
            e[i]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    seq_t rad = (seq_t)1;
    for (int j = 0; j < 80; ++j)
        if (e[j]) rad *= (seq_t)pr[j];
    seq_t result = (seq_t)0;
    for (int j = 0; j < 80; ++j)
        if (e[j]) result += (seq_t)e[j] * (rad / (seq_t)pr[j]);
    return result;
}

static uint64_t *rgs_res = NULL;
static seq_t *rgs_dist = NULL;
static size_t rgs_done = 0;
static size_t rgs_cap = 0;
static size_t rgs_nd = 0;

seq_t a(idx_t n)
{
    size_t need = (size_t)n + 1;
    if (need > rgs_done) {
        if (need > rgs_cap) {
            size_t nc = rgs_cap ? rgs_cap : 1024;
            while (nc < need) nc *= 2;
            uint64_t *nr = (uint64_t *)realloc(rgs_res, nc * sizeof(uint64_t));
            rgs_res = nr;
            if (rgs_dist == NULL) {
                rgs_dist = mem_new(seq_t, nc);
            } else {
                rgs_dist = mem_resize(seq_t, rgs_dist, nc);
            }
            rgs_cap = nc;
        }
        for (size_t i = rgs_done; i < need; ++i) {
            seq_t v = A366801_val((idx_t)i);
            size_t k;
            for (k = 0; k < rgs_nd; ++k)
                if (rgs_dist[k] == v) break;
            if (k == rgs_nd) {
                rgs_dist[rgs_nd++] = v;
            }
            rgs_res[i] = (uint64_t)(k + 1);
        }
        rgs_done = need;
    }
    return (seq_t)rgs_res[(size_t)n];
}
