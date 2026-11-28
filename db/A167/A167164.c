/*
 * A167164  The number which is "catapulted" by n in the generation of the
 *          Catapult Sequence (A167161).
 * https://oeis.org/A167164
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   no closed form; computed by simulating the catapult process of
 *            A167161. The tail of the permutation is kept as a queue T: at
 *            each step v = pop(T) fires, x = pop(T) is catapulted and
 *            reinserted at index v of T. a(v) = x. T is a counted block list
 *            (Fenwick tree over block sizes), and the untouched...
 * Range:     u8 n <= 28, u16 n <= 28, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

#define CS_LCAP  1024u
#define CS_LHALF 512u
#define CS_UNK   0xFFFFFFFFu

typedef struct { uint32_t *d; uint32_t st, len; } cs_leaf;

static cs_leaf  *cs_L = NULL;
static size_t    cs_nl = 0, cs_lcap = 0;
static size_t   *cs_fw = NULL;          /* Fenwick, 1-based, size cs_lcap+1 */
static size_t    cs_total = 0;          /* materialized length of T */
static uint32_t  cs_next = 0;           /* first natural not yet materialized */
static uint32_t *cs_res = NULL;
static size_t    cs_rescap = 0;

static void cs_rebuild(void)
{
    size_t k;
    for (k = 1; k <= cs_nl; ++k) cs_fw[k] = cs_L[k - 1].len;
    for (k = 1; k <= cs_nl; ++k) {
        size_t p = k + (k & (~k + 1));
        if (p <= cs_nl) cs_fw[p] += cs_fw[k];
    }
}

static void cs_inc(size_t i)
{
    size_t k;
    for (k = i + 1; k <= cs_nl; k += k & (~k + 1)) cs_fw[k]++;
}

static void cs_dec(size_t i)
{
    size_t k;
    for (k = i + 1; k <= cs_nl; k += k & (~k + 1)) cs_fw[k]--;
}

static void cs_insert_leaf(size_t idx, cs_leaf lf)
{
    if (cs_nl + 1 > cs_lcap) {
        size_t nc = cs_lcap ? cs_lcap * 2 : 64;
        cs_L = (cs_leaf *)realloc(cs_L, nc * sizeof(cs_leaf));
        cs_fw = (size_t *)realloc(cs_fw, (nc + 1) * sizeof(size_t));
        cs_lcap = nc;
    }
    memmove(cs_L + idx + 1, cs_L + idx, (cs_nl - idx) * sizeof(cs_leaf));
    cs_L[idx] = lf;
    cs_nl++;
    cs_rebuild();
}

static cs_leaf cs_new_leaf(void)
{
    cs_leaf lf;
    lf.d = (uint32_t *)malloc(CS_LCAP * sizeof(uint32_t));
    lf.st = 0;
    lf.len = 0;
    return lf;
}

static void cs_push_back(uint32_t x)
{
    cs_leaf *lf;
    if (cs_nl == 0 || cs_L[cs_nl - 1].len >= CS_LHALF)
        cs_insert_leaf(cs_nl, cs_new_leaf());
    lf = &cs_L[cs_nl - 1];
    if (lf->st + lf->len == CS_LCAP) {
        memmove(lf->d, lf->d + lf->st, lf->len * sizeof(uint32_t));
        lf->st = 0;
    }
    lf->d[lf->st + lf->len] = x;
    lf->len++;
    cs_total++;
    cs_inc(cs_nl - 1);
}

static uint32_t cs_pop_front(void)
{
    cs_leaf *lf;
    uint32_t x;
    if (cs_total == 0) return cs_next++;
    lf = &cs_L[0];
    x = lf->d[lf->st];
    lf->st++;
    lf->len--;
    cs_total--;
    if (lf->len == 0 && cs_nl > 1) {
        free(lf->d);
        memmove(cs_L, cs_L + 1, (cs_nl - 1) * sizeof(cs_leaf));
        cs_nl--;
        cs_rebuild();
    } else {
        if (lf->len == 0) lf->st = 0;
        cs_dec(0);
    }
    return x;
}

static void cs_find(size_t v, size_t *leaf, size_t *j)
{
    size_t pos = 0, rem = v, step = 1;
    while (step * 2 <= cs_nl) step *= 2;
    for (; step; step >>= 1) {
        if (pos + step <= cs_nl && cs_fw[pos + step] <= rem) {
            pos += step;
            rem -= cs_fw[pos];
        }
    }
    *leaf = pos;
    *j = rem;
}

static void cs_insert(size_t v, uint32_t x)
{
    size_t i, j;
    cs_leaf *lf;
    while (cs_total < v) cs_push_back(cs_next++);
    if (v == cs_total) { cs_push_back(x); return; }
    cs_find(v, &i, &j);
    lf = &cs_L[i];
    if (lf->len == CS_LCAP) {
        cs_leaf nd = cs_new_leaf();
        uint32_t m = lf->len - CS_LHALF;
        memcpy(nd.d, lf->d + lf->st + CS_LHALF, m * sizeof(uint32_t));
        nd.len = m;
        lf->len = CS_LHALF;
        cs_insert_leaf(i + 1, nd);
        if (j > CS_LHALF) { i++; j -= CS_LHALF; }
        lf = &cs_L[i];
    }
    if (lf->st > 0 && j < lf->len / 2) {
        memmove(lf->d + lf->st - 1, lf->d + lf->st, j * sizeof(uint32_t));
        lf->st--;
    } else {
        if (lf->st + lf->len == CS_LCAP) {
            memmove(lf->d, lf->d + lf->st, lf->len * sizeof(uint32_t));
            lf->st = 0;
        }
        memmove(lf->d + lf->st + j + 1, lf->d + lf->st + j,
                (lf->len - j) * sizeof(uint32_t));
    }
    lf->d[lf->st + j] = x;
    lf->len++;
    cs_total++;
    cs_inc(i);
}

static void cs_step(void)
{
    uint32_t v = cs_pop_front();
    uint32_t x = cs_pop_front();
    if ((size_t)v >= cs_rescap) {
        size_t nc = cs_rescap ? cs_rescap * 2 : 4096;
        size_t k;
        while (nc <= (size_t)v) nc *= 2;
        cs_res = (uint32_t *)realloc(cs_res, nc * sizeof(uint32_t));
        for (k = cs_rescap; k < nc; ++k) cs_res[k] = CS_UNK;
        cs_rescap = nc;
    }
    cs_res[v] = x;
    cs_insert((size_t)v, x);
}

seq_t a(idx_t n)
{
    size_t nn = (size_t)n;
    while (nn >= cs_rescap || cs_res[nn] == CS_UNK) cs_step();
    return (seq_t)cs_res[nn];
}
