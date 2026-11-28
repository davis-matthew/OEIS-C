/*
 * A161593  Lengths of new periods in the RATS sequence (0 replacing
 *          infinity).
 * https://oeis.org/A161593
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  more, nonn, base, changed
 * Formula:   search. a(1) = 0 (divergent/infinite case). For n >= 2, seeds j
 *            are enumerated by digit length L. j + rev(j) depends only on the
 *            pair sums s_i = d_i + d_{L-1-i}, so each pair-sum vector is
 *            mapped once, and the smallest j giving that vector is used.
 *            Every RATS trajectory (x -> A036839(x)) is follo...
 * Range:     u8 n <= 14, u16 n <= 14, u32 n <= 14, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define R161593_DIVLIM 800
#define R161593_MAXL   14

typedef struct {
    uint16_t k[9];
    uint8_t used;
    int val;    /* >=0 cycle id, -1 divergent, <=-2 in progress at pos -(val+2) */
} R161593_ent;

static R161593_ent *R161593_tab = NULL;
static size_t R161593_cap = 0, R161593_cnt = 0;

static int *R161593_clen = NULL;
static uint64_t *R161593_cminj = NULL;
static size_t R161593_ncyc = 0, R161593_ccap = 0;

static int *R161593_out = NULL;
static size_t R161593_nout = 0, R161593_ocap = 0;
static int R161593_nextL = 1;

static uint16_t *R161593_traj = NULL;
static size_t R161593_tcap = 0;

/* first-state cache: packed 4-bit counts -> result */
static uint64_t *R161593_fk = NULL;
static int *R161593_fv = NULL;
static size_t R161593_fcap = 0, R161593_fcnt = 0;

static size_t R161593_hash(const uint16_t *k)
{
    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < 9; ++i) { h ^= k[i]; h *= 1099511628211ULL; }
    return (size_t)(h ^ (h >> 29));
}

static size_t R161593_slot(R161593_ent *t, size_t cap, const uint16_t *k)
{
    size_t m = cap - 1, i = R161593_hash(k) & m;
    while (t[i].used && memcmp(t[i].k, k, sizeof(uint16_t) * 9) != 0) i = (i + 1) & m;
    return i;
}

static void R161593_grow(void)
{
    size_t nc = R161593_cap ? R161593_cap * 2 : ((size_t)1 << 16);
    R161593_ent *nt = (R161593_ent *)calloc(nc, sizeof(R161593_ent));
    for (size_t i = 0; i < R161593_cap; ++i) {
        if (R161593_tab[i].used) {
            size_t s = R161593_slot(nt, nc, R161593_tab[i].k);
            nt[s] = R161593_tab[i];
        }
    }
    free(R161593_tab);
    R161593_tab = nt;
    R161593_cap = nc;
}

static R161593_ent *R161593_find(const uint16_t *k)
{
    size_t s = R161593_slot(R161593_tab, R161593_cap, k);
    return R161593_tab[s].used ? &R161593_tab[s] : NULL;
}

static void R161593_put(const uint16_t *k, int v)
{
    if ((R161593_cnt + 1) * 2 > R161593_cap) R161593_grow();
    size_t s = R161593_slot(R161593_tab, R161593_cap, k);
    if (!R161593_tab[s].used) {
        R161593_tab[s].used = 1;
        memcpy(R161593_tab[s].k, k, sizeof(uint16_t) * 9);
        R161593_cnt++;
    }
    R161593_tab[s].val = v;
}

static size_t R161593_fslot(uint64_t *keys, size_t cap, uint64_t key)
{
    size_t m = cap - 1;
    size_t i = (size_t)((key * 0x9E3779B97F4A7C15ULL) >> 20) & m;
    while (keys[i] != UINT64_MAX && keys[i] != key) i = (i + 1) & m;
    return i;
}

static void R161593_fgrow(void)
{
    size_t nc = R161593_fcap ? R161593_fcap * 2 : ((size_t)1 << 16);
    uint64_t *nk = (uint64_t *)malloc(nc * sizeof(uint64_t));
    int *nv = (int *)malloc(nc * sizeof(int));
    for (size_t i = 0; i < nc; ++i) nk[i] = UINT64_MAX;
    for (size_t i = 0; i < R161593_fcap; ++i) {
        if (R161593_fk[i] != UINT64_MAX) {
            size_t s = R161593_fslot(nk, nc, R161593_fk[i]);
            nk[s] = R161593_fk[i];
            nv[s] = R161593_fv[i];
        }
    }
    free(R161593_fk);
    free(R161593_fv);
    R161593_fk = nk;
    R161593_fv = nv;
    R161593_fcap = nc;
}

/* d little-endian of length L: digit counts (1..9) of d + reverse(d) */
static void R161593_addrev(const unsigned char *d, int L, uint16_t *out)
{
    int cnt[10] = {0};
    int carry = 0;
    for (int i = 0; i < L; ++i) {
        int s = d[i] + d[L - 1 - i] + carry;
        cnt[s % 10]++;
        carry = s / 10;
    }
    if (carry) cnt[carry]++;
    for (int i = 0; i < 9; ++i) out[i] = (uint16_t)cnt[i + 1];
}

static int R161593_total(const uint16_t *c)
{
    int t = 0;
    for (int i = 0; i < 9; ++i) t += c[i];
    return t;
}

static int R161593_conway(const uint16_t *c)
{
    if (c[0] != 1 || c[1] != 1 || c[2] < 2 || c[3] != 4) return 0;
    for (int i = 4; i < 9; ++i) if (c[i]) return 0;
    return 1;
}

static void R161593_step(const uint16_t *c, uint16_t *out)
{
    unsigned char d[R161593_DIVLIM + 4];
    int L = R161593_total(c);
    int pos = L - 1;
    for (int dig = 1; dig <= 9; ++dig)
        for (int t = 0; t < c[dig - 1]; ++t) d[pos--] = (unsigned char)dig;
    R161593_addrev(d, L, out);
}

static int R161593_resolve(const uint16_t *start)
{
    uint16_t cur[9], nxt[9];
    memcpy(cur, start, sizeof(cur));
    size_t tlen = 0;
    int result;
    for (;;) {
        if (R161593_total(cur) > R161593_DIVLIM || R161593_conway(cur)) { result = -1; break; }
        R161593_ent *e = R161593_find(cur);
        if (e) {
            if (e->val >= -1) { result = e->val; break; }
            size_t p = (size_t)(-(e->val + 2));
            if (R161593_ncyc >= R161593_ccap) {
                R161593_ccap = R161593_ccap ? R161593_ccap * 2 : 64;
                R161593_clen = (int *)realloc(R161593_clen, R161593_ccap * sizeof(int));
                R161593_cminj = (uint64_t *)realloc(R161593_cminj, R161593_ccap * sizeof(uint64_t));
            }
            R161593_clen[R161593_ncyc] = (int)(tlen - p);
            R161593_cminj[R161593_ncyc] = UINT64_MAX;
            result = (int)R161593_ncyc;
            R161593_ncyc++;
            break;
        }
        if (tlen >= R161593_tcap) {
            R161593_tcap = R161593_tcap ? R161593_tcap * 2 : 1024;
            R161593_traj = (uint16_t *)realloc(R161593_traj, R161593_tcap * 9 * sizeof(uint16_t));
        }
        memcpy(R161593_traj + 9 * tlen, cur, sizeof(cur));
        R161593_put(cur, -(int)(tlen + 2));
        tlen++;
        R161593_step(cur, nxt);
        memcpy(cur, nxt, sizeof(cur));
    }
    for (size_t i = 0; i < tlen; ++i) R161593_put(R161593_traj + 9 * i, result);
    return result;
}

static int R161593_first(uint64_t key)
{
    if ((R161593_fcnt + 1) * 2 > R161593_fcap) R161593_fgrow();
    size_t s = R161593_fslot(R161593_fk, R161593_fcap, key);
    if (R161593_fk[s] == key) return R161593_fv[s];
    uint16_t c[9];
    for (int d = 0; d < 9; ++d) c[d] = (uint16_t)((key >> (4 * d)) & 15);
    int v = R161593_resolve(c);
    s = R161593_fslot(R161593_fk, R161593_fcap, key);
    R161593_fk[s] = key;
    R161593_fv[s] = v;
    R161593_fcnt++;
    return v;
}

static void R161593_level(int L)
{
    int h = L / 2, odd = L & 1, nv = h + odd;
    int var[8], lo[8], hi[8];
    uint64_t pk[R161593_MAXL + 2];
    int cr[R161593_MAXL + 2];
    size_t lstart = R161593_ncyc;

    for (int i = 0; i < nv; ++i) {
        if (i < h) { lo[i] = (i == 0) ? 1 : 0; hi[i] = 18; }
        else { lo[i] = (L == 1) ? 1 : 0; hi[i] = 9; }
        var[i] = lo[i];
    }
    pk[0] = 0;
    cr[0] = 0;
    int start = 0;
    for (;;) {
        for (int k = start; k < L; ++k) {
            int base;
            if (k < h) base = var[k];
            else if (k >= L - h) base = var[L - 1 - k];
            else base = 2 * var[h];
            int v = base + cr[k];
            int d = v >= 10 ? v - 10 : v;
            cr[k + 1] = v >= 10;
            pk[k + 1] = pk[k] + (d ? ((uint64_t)1 << (4 * (d - 1))) : 0);
        }
        uint64_t key = pk[L] + (cr[L] ? 1 : 0);
        int r = R161593_first(key);
        if (r >= 0 && (size_t)r >= lstart) {
            int D[R161593_MAXL + 2];
            for (int i = 0; i < h; ++i) {
                int a = var[i] - 9, lb = (i == 0) ? 1 : 0;
                if (a < lb) a = lb;
                D[i] = a;
                D[L - 1 - i] = var[i] - a;
            }
            if (odd) D[h] = var[h];
            uint64_t j = 0;
            for (int i = 0; i < L; ++i) j = j * 10 + (uint64_t)D[i];
            if (j < R161593_cminj[r]) R161593_cminj[r] = j;
        }
        int i = nv - 1;
        while (i >= 0 && var[i] == hi[i]) { var[i] = lo[i]; i--; }
        if (i < 0) break;
        var[i]++;
        start = i;
    }

    size_t nn = R161593_ncyc - lstart;
    size_t *ids = (size_t *)malloc((nn ? nn : 1) * sizeof(size_t));
    for (size_t i = 0; i < nn; ++i) ids[i] = lstart + i;
    for (size_t i = 1; i < nn; ++i) {
        size_t x = ids[i], p = i;
        while (p > 0 && R161593_cminj[ids[p - 1]] > R161593_cminj[x]) { ids[p] = ids[p - 1]; p--; }
        ids[p] = x;
    }
    for (size_t i = 0; i < nn; ++i) {
        if (R161593_nout >= R161593_ocap) {
            R161593_ocap = R161593_ocap ? R161593_ocap * 2 : 64;
            R161593_out = (int *)realloc(R161593_out, R161593_ocap * sizeof(int));
        }
        R161593_out[R161593_nout++] = R161593_clen[ids[i]];
    }
    free(ids);
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    size_t need = (size_t)(n - 1);
    if (R161593_cap == 0) R161593_grow();
    if (R161593_fcap == 0) R161593_fgrow();
    while (R161593_nout < need && R161593_nextL <= R161593_MAXL) {
        R161593_level(R161593_nextL);
        R161593_nextL++;
    }
    if (R161593_nout < need) return (seq_t)0;
    return (seq_t)R161593_out[need - 1];
}
