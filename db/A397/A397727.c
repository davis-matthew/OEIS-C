/*
 * A397727  Inverse permutation to A397726.
 * https://oeis.org/A397727
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A397726(k) = n (inverse permutation);
 *            computed by generating A397726 (a(0)=0; append a(k)+r^2,
 *            a(k)+s^2 with 0<r<s minimal avoiding duplicates) until n appears
 * Range:     u8 n <= 35, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *HK = NULL;      /* keys */
static size_t *HI = NULL;     /* index of key in A397726 */
static bool *HU = NULL;       /* occupancy */
static size_t HSIZE = 0, HCOUNT = 0;

static seq_t *SQ = NULL;
static size_t SQ_CAP = 0, SQ_LEN = 0, NEXT_K = 0;

static size_t h_slot(seq_t v, size_t size)
{
    return (size_t)(v % (seq_t)size);
}

static void h_resize(size_t ns)
{
    seq_t *nk = mem_new(seq_t, ns);
    size_t *ni = (size_t *)calloc(ns, sizeof(size_t));
    bool *nu = (bool *)calloc(ns, sizeof(bool));
    if (!nk || !ni || !nu) exit(1);
    for (size_t i = 0; i < HSIZE; ++i) {
        if (HU[i]) {
            size_t j = h_slot(HK[i], ns);
            while (nu[j]) j = (j + 1) % ns;
            nk[j] = HK[i];
            ni[j] = HI[i];
            nu[j] = true;
        }
    }
    if (HK) mem_free(HK);
    free(HI);
    free(HU);
    HK = nk; HI = ni; HU = nu; HSIZE = ns;
}

static bool h_find(seq_t v, size_t *idx)
{
    size_t j = h_slot(v, HSIZE);
    while (HU[j]) {
        if (HK[j] == v) {
            if (idx) *idx = HI[j];
            return true;
        }
        j = (j + 1) % HSIZE;
    }
    return false;
}

static void h_insert(seq_t v, size_t idx)
{
    if ((HCOUNT + 1) * 2 > HSIZE) h_resize(HSIZE * 2);
    size_t j = h_slot(v, HSIZE);
    while (HU[j]) j = (j + 1) % HSIZE;
    HK[j] = v;
    HI[j] = idx;
    HU[j] = true;
    HCOUNT++;
}

static void sq_ensure(size_t need)
{
    if (need <= SQ_CAP) return;
    size_t nc = SQ_CAP ? SQ_CAP * 2 : 64;
    while (nc < need) nc *= 2;
    seq_t *t = mem_resize(seq_t, SQ, nc);
    if (!t) exit(1);
    SQ = t;
    SQ_CAP = nc;
}

static void gen_step(void)
{
    seq_t base = SQ[NEXT_K];
    idx_t r = 1;
    seq_t vr;
    for (;;) {
        vr = base + (seq_t)r * (seq_t)r;
        if (!h_find(vr, NULL)) break;
        ++r;
    }
    idx_t s = r + 1;
    seq_t vs;
    for (;;) {
        vs = base + (seq_t)s * (seq_t)s;
        if (!h_find(vs, NULL)) break;
        ++s;
    }
    sq_ensure(SQ_LEN + 2);
    SQ[SQ_LEN] = vr;
    SQ[SQ_LEN + 1] = vs;
    h_insert(vr, SQ_LEN);
    h_insert(vs, SQ_LEN + 1);
    SQ_LEN += 2;
    ++NEXT_K;
}

seq_t a(idx_t n)
{
    if (SQ_LEN == 0) {
        h_resize(64);
        sq_ensure(1);
        SQ[0] = 0;
        SQ_LEN = 1;
        h_insert((seq_t)0, 0);
    }
    size_t idx;
    for (;;) {
        if (h_find((seq_t)n, &idx))
            return (seq_t)idx;
        gen_step();
    }
}
