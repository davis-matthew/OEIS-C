/*
 * A132599  Record values in A132597.
 * https://oeis.org/A132599
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- simulate A132597 (S = concatenation of 1,2,3,... in
 *            ternary; A132597(k) = 1-based position of the first occurrence
 *            of k (ternary) in S, which is then replaced by A132597(k) in
 *            ternary), and a(n) = n-th record value of it. S is held as a
 *            linked list of digits with order labels, a Fenwick...
 * Range:     u8 n <= 22, u16 n <= 598, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* ---- digit nodes (node 0 is a head sentinel) ---- */
static uint8_t  *G_ch = NULL;
static int32_t  *G_nx = NULL, *G_pv = NULL, *G_nc = NULL;
static uint32_t *G_sl = NULL;
static uint64_t *G_lb = NULL;
static uint8_t  *G_al = NULL;
static size_t G_ncap = 0, G_nn = 0;
static int32_t G_tail = 0;
static uint64_t G_nlive = 0;
static uint32_t G_next_slot = 1;

/* ---- Fenwick tree over slots ---- */
static int32_t *G_cnt = NULL, *G_fen = NULL;
static size_t G_fcap = 0;

/* ---- per-code heaps for current word length L ---- */
static int G_L = 0;
static size_t G_ncodes = 0;
static int32_t **G_hp = NULL;
static uint32_t *G_hsz = NULL, *G_hcap = NULL;

static uint64_t G_walk = 0;
static uint64_t G_k = 0, G_next_ext = 1;

static int32_t A_new_node(void)
{
    if (G_nn == G_ncap) {
        size_t nc = G_ncap ? G_ncap * 2 : 1024;
        G_ch = (uint8_t*)realloc(G_ch, nc);
        G_nx = (int32_t*)realloc(G_nx, nc * sizeof(int32_t));
        G_pv = (int32_t*)realloc(G_pv, nc * sizeof(int32_t));
        G_nc = (int32_t*)realloc(G_nc, nc * sizeof(int32_t));
        G_sl = (uint32_t*)realloc(G_sl, nc * sizeof(uint32_t));
        G_lb = (uint64_t*)realloc(G_lb, nc * sizeof(uint64_t));
        G_al = (uint8_t*)realloc(G_al, nc);
        G_ncap = nc;
    }
    int32_t id = (int32_t)G_nn++;
    G_nc[id] = -1;
    G_al[id] = 1;
    G_nx[id] = -1;
    G_pv[id] = -1;
    return id;
}

static void A_fen_rebuild(void)
{
    for (size_t i = 1; i <= G_fcap; i++) G_fen[i] = G_cnt[i - 1];
    for (size_t i = 1; i <= G_fcap; i++) {
        size_t j = i + (i & (~i + 1));
        if (j <= G_fcap) G_fen[j] += G_fen[i];
    }
}

static void A_ensure_slot(size_t s)
{
    if (s < G_fcap) return;
    size_t nc = G_fcap ? G_fcap : 1024;
    while (nc <= s) nc *= 2;
    G_cnt = (int32_t*)realloc(G_cnt, nc * sizeof(int32_t));
    memset(G_cnt + G_fcap, 0, (nc - G_fcap) * sizeof(int32_t));
    G_fen = (int32_t*)realloc(G_fen, (nc + 1) * sizeof(int32_t));
    G_fcap = nc;
    A_fen_rebuild();
}

static void A_fen_add(uint32_t s, int32_t d)
{
    G_cnt[s] += d;
    for (size_t i = (size_t)s + 1; i <= G_fcap; i += i & (~i + 1)) G_fen[i] += d;
}

static uint64_t A_fen_prefix(uint32_t s) /* sum of cnt[0..s-1] */
{
    int64_t r = 0;
    for (size_t i = s; i > 0; i -= i & (~i + 1)) r += G_fen[i];
    return (uint64_t)r;
}

static void A_heap_push(size_t c, int32_t x)
{
    if (G_hsz[c] == G_hcap[c]) {
        uint32_t nc = G_hcap[c] ? G_hcap[c] * 2 : 4;
        G_hp[c] = (int32_t*)realloc(G_hp[c], nc * sizeof(int32_t));
        G_hcap[c] = nc;
    }
    int32_t *h = G_hp[c];
    uint32_t i = G_hsz[c]++;
    uint64_t key = G_lb[x];
    while (i > 0) {
        uint32_t p = (i - 1) / 2;
        if (G_lb[h[p]] <= key) break;
        h[i] = h[p];
        i = p;
    }
    h[i] = x;
}

static void A_sift_down(int32_t *h, uint32_t n, uint32_t i)
{
    int32_t x = h[i];
    uint64_t key = G_lb[x];
    for (;;) {
        uint32_t l = 2 * i + 1;
        if (l >= n) break;
        uint32_t m = l;
        if (l + 1 < n && G_lb[h[l + 1]] < G_lb[h[l]]) m = l + 1;
        if (G_lb[h[m]] >= key) break;
        h[i] = h[m];
        i = m;
    }
    h[i] = x;
}

static int32_t A_heap_query(size_t c)
{
    while (G_hsz[c] > 0) {
        int32_t t = G_hp[c][0];
        if (G_al[t] && G_nc[t] == (int32_t)c) return t;
        uint32_t n = --G_hsz[c];
        if (n > 0) {
            G_hp[c][0] = G_hp[c][n];
            A_sift_down(G_hp[c], n, 0);
        }
    }
    return -1;
}

static int32_t A_calc_code(int32_t x)
{
    int32_t c = 0, y = x;
    for (int i = 0; i < G_L; i++) {
        if (y < 0) return -1;
        c = c * 3 + G_ch[y];
        y = G_nx[y];
    }
    return c;
}

static void A_upd(int32_t x)
{
    int32_t c = A_calc_code(x);
    if (c != G_nc[x]) {
        G_nc[x] = c;
        if (c >= 0) A_heap_push((size_t)c, x);
    }
}

static void A_upd_range(int32_t s, int32_t e)
{
    int32_t y = s;
    for (;;) {
        A_upd(y);
        if (y == e) break;
        y = G_nx[y];
    }
}

static int32_t A_back(int32_t x, int steps)
{
    while (steps > 0 && G_pv[x] != 0) {
        x = G_pv[x];
        steps--;
    }
    return x;
}

static void A_build_index(int L)
{
    if (G_hp) {
        for (size_t c = 0; c < G_ncodes; c++) free(G_hp[c]);
        free(G_hp); free(G_hsz); free(G_hcap);
    }
    G_L = L;
    size_t n = 1;
    for (int i = 0; i < L; i++) n *= 3;
    G_ncodes = n;
    G_hp = (int32_t**)calloc(n, sizeof(int32_t*));
    G_hsz = (uint32_t*)calloc(n, sizeof(uint32_t));
    G_hcap = (uint32_t*)calloc(n, sizeof(uint32_t));
    for (int32_t y = G_nx[0]; y >= 0; y = G_nx[y]) {
        G_nc[y] = -1;
        A_upd(y);
    }
}

static void A_renorm(void)
{
    uint32_t i = 0;
    G_lb[0] = 0;
    G_sl[0] = 0;
    for (int32_t y = G_nx[0]; y >= 0; y = G_nx[y]) {
        ++i;
        G_sl[y] = i;
        G_lb[y] = (uint64_t)i << 32;
    }
    G_next_slot = i + 1;
    A_ensure_slot(G_next_slot);
    memset(G_cnt, 0, G_fcap * sizeof(int32_t));
    for (uint32_t s = 1; s <= i; s++) G_cnt[s] = 1;
    A_fen_rebuild();
    for (size_t c = 0; c < G_ncodes; c++) {
        int32_t *h = G_hp[c];
        uint32_t n = G_hsz[c], m = 0;
        for (uint32_t j = 0; j < n; j++) {
            int32_t t = h[j];
            if (G_al[t] && G_nc[t] == (int32_t)c) h[m++] = t;
        }
        G_hsz[c] = m;
        if (m > 1)
            for (uint32_t j = m / 2; j-- > 0;) A_sift_down(h, m, j);
    }
    G_walk = 0;
}

static void A_append_num(uint64_t m)
{
    uint8_t d[64];
    int len = 0;
    do { d[len++] = (uint8_t)(m % 3); m /= 3; } while (m);
    int32_t old_tail = G_tail;
    for (int i = len - 1; i >= 0; i--) {
        int32_t x = A_new_node();
        G_ch[x] = d[i];
        uint32_t s = G_next_slot++;
        A_ensure_slot(s);
        G_sl[x] = s;
        G_lb[x] = (uint64_t)s << 32;
        G_pv[x] = G_tail;
        G_nx[x] = -1;
        G_nx[G_tail] = x;
        G_tail = x;
        A_fen_add(s, 1);
        G_nlive++;
    }
    if (G_L > 0) {
        int32_t st;
        if (old_tail == 0 || G_L == 1) st = G_nx[old_tail];
        else st = A_back(old_tail, G_L - 2);
        A_upd_range(st, G_tail);
    }
}

static uint64_t A_rank(int32_t x)
{
    uint32_t s = G_sl[x];
    uint64_t r = A_fen_prefix(s);
    int32_t y = G_pv[x];
    while (y != 0 && G_sl[y] == s) {
        r++;
        y = G_pv[y];
        G_walk++;
    }
    return r;
}

static void A_replace_at(int32_t x0, uint64_t v)
{
    int32_t p = G_pv[x0];
    int32_t y = x0;
    for (int i = 0; i < G_L; i++) {
        G_al[y] = 0;
        A_fen_add(G_sl[y], -1);
        G_nlive--;
        y = G_nx[y];
    }
    int32_t q = y;
    G_nx[p] = q;
    if (q >= 0) G_pv[q] = p; else G_tail = p;

    uint8_t d[64];
    int R = 0;
    do { d[R++] = (uint8_t)(v % 3); v /= 3; } while (v);

    uint64_t lo = G_lb[p];
    uint64_t hi = (q >= 0 && G_sl[q] == G_sl[p]) ? G_lb[q]
                                                 : ((uint64_t)G_sl[p] + 1) << 32;
    if (hi - lo < (uint64_t)R + 1) {
        A_renorm();
        lo = G_lb[p];
        hi = (q >= 0 && G_sl[q] == G_sl[p]) ? G_lb[q]
                                            : ((uint64_t)G_sl[p] + 1) << 32;
    }
    uint64_t stp = (hi - lo) / (uint64_t)(R + 1);
    uint32_t s = G_sl[p];
    int32_t prev = p, first = -1;
    int cntn = 0;
    for (int i = R - 1; i >= 0; i--) {
        int32_t x = A_new_node();
        ++cntn;
        G_ch[x] = d[i];
        G_sl[x] = s;
        G_lb[x] = lo + stp * (uint64_t)cntn;
        G_pv[x] = prev;
        G_nx[prev] = x;
        prev = x;
        if (first < 0) first = x;
    }
    G_nx[prev] = q;
    if (q >= 0) G_pv[q] = prev; else G_tail = prev;
    A_fen_add(s, R);
    G_nlive += (uint64_t)R;

    int32_t st;
    if (p == 0 || G_L == 1) st = first;
    else st = A_back(p, G_L - 2);
    A_upd_range(st, prev);
}

static uint64_t A_step(void)
{
    uint64_t k = ++G_k;
    int L = 0;
    uint64_t t = k;
    while (t) { L++; t /= 3; }
    if (L != G_L) A_build_index(L);
    int32_t x;
    while ((x = A_heap_query((size_t)k)) < 0) A_append_num(G_next_ext++);
    uint64_t v = A_rank(x) + 1;
    A_replace_at(x, v);
    if (G_walk > G_nlive + 4096) A_renorm();
    return v;
}

seq_t a(idx_t n)
{
    static uint64_t *rec = NULL;
    static size_t rcap = 0, rcnt = 0;
    static uint64_t cur = 0;

    if (n == 0) return (seq_t)0;

    if (G_ncap == 0) {
        int32_t h = A_new_node();
        G_ch[h] = 0;
        G_sl[h] = 0;
        G_lb[h] = 0;
        G_tail = h;
        A_ensure_slot(1);
    }

    while ((idx_t)rcnt < n) {
        uint64_t v = A_step();
        if (v > cur) {
            cur = v;
            if (rcnt == rcap) {
                rcap = rcap ? rcap * 2 : 256;
                rec = (uint64_t*)realloc(rec, rcap * sizeof(uint64_t));
            }
            rec[rcnt++] = v;
        }
    }
    return (seq_t)rec[n - 1];
}
