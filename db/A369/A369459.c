/*
 * A369459  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A369458(i) = A369458(j) for all i, j >= 0.
 * https://oeis.org/A369459
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A369458, i.e.
 *            a(n) = 1 + number of distinct values of A369458 that first
 *            appear before the first occurrence of A369458(n); A369458(n) =
 *            A003415(odd part of A163511(n)); computed by ranking values in
 *            order of first appearance
 * Range:     u8 n <= 36, u16 n <= 802, u32 n <= 45094, u64 n <= 65537,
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

static uint32_t A369459_pr[64];
static int A369459_pinit = 0;

static seq_t A369459_A369458(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!A369459_pinit) {
        int np = 0;
        for (uint32_t c = 2; np < 64; ++c) {
            int ok = 1;
            for (int j = 0; j < np && (uint64_t)A369459_pr[j] * A369459_pr[j] <= c; ++j)
                if (c % A369459_pr[j] == 0) { ok = 0; break; }
            if (ok) A369459_pr[np++] = c;
        }
        A369459_pinit = 1;
    }
    uint32_t ex[64];
    int cnt = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    while (tmp) {
        if (tmp & 1) {
            ex[cnt++] = (uint32_t)(bitpos - prev - 1);
            prev = bitpos;
        }
        ++bitpos;
        tmp >>= 1;
    }
    ex[cnt - 1] += 1;

    seq_t m = 1;
    for (int i = 1; i < cnt; ++i)
        for (uint32_t e = 0; e < ex[i]; ++e)
            m *= (seq_t)A369459_pr[i];

    seq_t res = 0;
    for (int i = 1; i < cnt; ++i) {
        if (ex[i] == 0) continue;
        res += (m / (seq_t)A369459_pr[i]) * (seq_t)ex[i];
    }
    return res;
}

static seq_t *A369459_vals = NULL;
static size_t *A369459_rank = NULL;
static size_t *A369459_reps = NULL;
static size_t A369459_done = 0;   /* indices 0..done-1 computed */
static size_t A369459_cap = 0;
static size_t A369459_distinct = 0;

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N >= A369459_cap) {
        size_t nc = N * 2 + 16;
        if (A369459_vals) mem_free(A369459_vals);
        if (A369459_rank) free(A369459_rank);
        if (A369459_reps) free(A369459_reps);
        A369459_vals = mem_new(seq_t, nc);
        A369459_rank = (size_t *)malloc(nc * sizeof(size_t));
        A369459_reps = (size_t *)malloc(nc * sizeof(size_t));
        A369459_cap = nc;
        A369459_done = 0;
        A369459_distinct = 0;
    }
    for (size_t m = A369459_done; m <= N; ++m) {
        seq_t v = A369459_A369458((idx_t)m);
        A369459_vals[m] = v;
        size_t found = 0;
        for (size_t j = 0; j < A369459_distinct; ++j) {
            if (A369459_vals[A369459_reps[j]] == v) { found = j + 1; break; }
        }
        if (!found) {
            A369459_reps[A369459_distinct++] = m;
            found = A369459_distinct;
        }
        A369459_rank[m] = found;
    }
    if (N + 1 > A369459_done) A369459_done = N + 1;
    return (seq_t)A369459_rank[N];
}
