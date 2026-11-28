/*
 * A359599  Terms of A358777 with record absolute values.
 * https://oeis.org/A359599
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, more
 * Formula:   a(n) = A358777(A359598(n)). A358777(m) = 0 for even m > 1, and
 *            for odd m it depends only on m's prime signature, so every
 *            record position is a number 3^e1*5^e2*7^e3*... with e1>=e2>=...
 *            . The code lists those numbers up to a bound B in increasing
 *            order. For each one it computes A358777(m) = -Sum_...
 * Range:     i8 n <= 11, i16 n <= 19, i32 n <= 19, i64 n <= 19, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef unsigned __int128 A359599_u128;

#define A359599_NP 40
static const uint32_t A359599_OP[A359599_NP] = {
    3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,
    79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179};

typedef struct {
    A359599_u128 v;
    uint8_t e[A359599_NP];
    uint8_t k;
} A359599_item;

static A359599_item *A359599_items = NULL;
static size_t A359599_cnt = 0, A359599_cap = 0;
static A359599_u128 A359599_B = 0;

static int32_t *A359599_hash = NULL;
static size_t A359599_hmask = 0;

static seq_t *A359599_aval = NULL;
static uint64_t A359599_C[A359599_NP + 1][A359599_NP + 1];

static seq_t *A359599_rec = NULL;
static size_t A359599_recn = 0, A359599_reccap = 0;

/* signature-enumeration state */
static int A359599_ng;
static int A359599_ge[A359599_NP], A359599_gr[A359599_NP];
static int A359599_cntx[256];
static int A359599_sigOm, A359599_maxE;

static void A359599_add(A359599_u128 v, const uint8_t *e, int k)
{
    if (A359599_cnt == A359599_cap) {
        size_t nc = A359599_cap ? A359599_cap * 2 : 1024;
        A359599_item *t = (A359599_item *)realloc(A359599_items, nc * sizeof(A359599_item));
        if (!t) exit(EXIT_FAILURE);
        A359599_items = t;
        A359599_cap = nc;
    }
    A359599_item *it = &A359599_items[A359599_cnt++];
    it->v = v;
    for (int i = 0; i < A359599_NP; ++i) it->e[i] = (i < k) ? e[i] : 0;
    it->k = (uint8_t)k;
}

static void A359599_gen(int idx, int maxe, A359599_u128 cur, uint8_t *e)
{
    A359599_add(cur, e, idx);
    if (idx >= A359599_NP) return;
    A359599_u128 p = A359599_OP[idx];
    for (int ex = 1; ex <= maxe; ++ex) {
        if (cur > A359599_B / p) break;
        cur *= p;
        e[idx] = (uint8_t)ex;
        A359599_gen(idx + 1, ex, cur, e);
    }
    e[idx] = 0;
}

static int A359599_cmp(const void *x, const void *y)
{
    const A359599_item *a1 = (const A359599_item *)x;
    const A359599_item *b1 = (const A359599_item *)y;
    if (a1->v < b1->v) return -1;
    if (a1->v > b1->v) return 1;
    return 0;
}

static size_t A359599_hf(A359599_u128 v)
{
    uint64_t lo = (uint64_t)v, hi = (uint64_t)(v >> 64);
    uint64_t h = lo * 0x9E3779B97F4A7C15ULL ^ (hi + 0x632BE59BD9B4E019ULL) * 0xC2B2AE3D27D4EB4FULL;
    h ^= h >> 31;
    return (size_t)h;
}

static int32_t A359599_lookup(A359599_u128 v)
{
    size_t h = A359599_hf(v) & A359599_hmask;
    while (A359599_hash[h] >= 0) {
        if (A359599_items[A359599_hash[h]].v == v) return A359599_hash[h];
        h = (h + 1) & A359599_hmask;
    }
    return -1;
}

static void A359599_enum(int g, int j, int rem, seq_t w, int om, seq_t *sum)
{
    if (g == A359599_ng) {
        if (om == A359599_sigOm) return;
        if ((A359599_sigOm - om) & 1) return;
        A359599_u128 val = 1;
        int p = 0;
        for (int ex = A359599_maxE; ex >= 1; --ex) {
            for (int t = 0; t < A359599_cntx[ex]; ++t) {
                A359599_u128 q = A359599_OP[p++];
                for (int z = 0; z < ex; ++z) val *= q;
            }
        }
        int32_t id = A359599_lookup(val);
        if (id < 0) exit(EXIT_FAILURE);
        *sum += w * A359599_aval[id];
        return;
    }
    int E = A359599_ge[g];
    if (j == E) {
        A359599_cntx[j] += rem;
        int nrem = (g + 1 < A359599_ng) ? A359599_gr[g + 1] : 0;
        A359599_enum(g + 1, 0, nrem, w, om + j * rem, sum);
        A359599_cntx[j] -= rem;
        return;
    }
    for (int c = 0; c <= rem; ++c) {
        A359599_cntx[j] += c;
        seq_t w2 = w * (seq_t)A359599_C[rem][c];
        A359599_enum(g, j + 1, rem - c, w2, om + j * c, sum);
        A359599_cntx[j] -= c;
    }
}

static void A359599_build(void)
{
    uint8_t e[A359599_NP];
    for (int i = 0; i < A359599_NP; ++i) e[i] = 0;
    A359599_cnt = 0;
    A359599_gen(0, 200, (A359599_u128)1, e);
    qsort(A359599_items, A359599_cnt, sizeof(A359599_item), A359599_cmp);

    size_t hs = 1;
    while (hs < 2 * A359599_cnt + 2) hs <<= 1;
    free(A359599_hash);
    A359599_hash = (int32_t *)malloc(hs * sizeof(int32_t));
    if (!A359599_hash) exit(EXIT_FAILURE);
    for (size_t i = 0; i < hs; ++i) A359599_hash[i] = -1;
    A359599_hmask = hs - 1;
    for (size_t i = 0; i < A359599_cnt; ++i) {
        size_t h = A359599_hf(A359599_items[i].v) & A359599_hmask;
        while (A359599_hash[h] >= 0) h = (h + 1) & A359599_hmask;
        A359599_hash[h] = (int32_t)i;
    }

    if (A359599_aval) mem_free(A359599_aval);
    A359599_aval = mem_new(seq_t, A359599_cnt + 1);

    for (size_t i = 0; i < A359599_cnt; ++i) {
        A359599_item *it = &A359599_items[i];
        int k = it->k;
        if (k == 0) { A359599_aval[i] = 1; continue; }
        A359599_ng = 0;
        A359599_sigOm = 0;
        for (int t = 0; t < k; ++t) {
            A359599_sigOm += it->e[t];
            if (A359599_ng > 0 && A359599_ge[A359599_ng - 1] == it->e[t])
                A359599_gr[A359599_ng - 1]++;
            else {
                A359599_ge[A359599_ng] = it->e[t];
                A359599_gr[A359599_ng] = 1;
                A359599_ng++;
            }
        }
        A359599_maxE = it->e[0];
        for (int t = 0; t <= A359599_maxE; ++t) A359599_cntx[t] = 0;
        seq_t sum = 0;
        A359599_enum(0, 0, A359599_gr[0], (seq_t)1, 0, &sum);
        A359599_aval[i] = -sum;
    }

    A359599_recn = 0;
    seq_t mx = 0;
    for (size_t i = 0; i < A359599_cnt; ++i) {
        seq_t b = A359599_aval[i];
        seq_t ab = b < 0 ? -b : b;
        if (ab > mx) {
            mx = ab;
            if (A359599_recn == A359599_reccap) {
                size_t nc = A359599_reccap ? A359599_reccap * 2 : 64;
                seq_t *t = mem_resize(seq_t, A359599_rec, nc);
                if (!t) exit(EXIT_FAILURE);
                A359599_rec = t;
                A359599_reccap = nc;
            }
            A359599_rec[A359599_recn++] = b;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A359599_C[0][0] == 0) {
        for (int i = 0; i <= A359599_NP; ++i) {
            A359599_C[i][0] = 1;
            for (int j = 1; j <= i; ++j)
                A359599_C[i][j] = A359599_C[i - 1][j - 1] + (j <= i - 1 ? A359599_C[i - 1][j] : 0);
        }
    }
    A359599_u128 cap = 1;
    for (int i = 0; i < 37; ++i) cap *= 10;
    while ((idx_t)A359599_recn < n) {
        if (A359599_B >= cap) return 0;
        if (A359599_B == 0) {
            A359599_B = 1;
            for (int i = 0; i < 15; ++i) A359599_B *= 10;
        } else if (A359599_B > cap / 100000) {
            A359599_B = cap;
        } else {
            A359599_B *= 100000;
        }
        A359599_build();
    }
    return A359599_rec[n - 1];
}
