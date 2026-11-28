/*
 * A050102  Numbers k such that A050100(k) < A050100(k+1).
 * https://oeis.org/A050102
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A050100(k) < A050100(k+1), i.e. A050100(k+1)
 *            = 10*A050100(k); A050100: a(1)=1; a(n)=floor(a(n-1)/3) if
 *            positive and not already seen, else 10*a(n-1). Computed by
 *            direct simulation with exact decimal big numbers and a hash set
 *            of seen values
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *g_cur = NULL, *g_tmp = NULL;
static size_t g_len = 0, g_cap = 0;
static size_t g_m = 0;              /* index of current A050100 term */
static uint64_t *g_tab = NULL;
static size_t g_tabcap = 0, g_tabcnt = 0;
static size_t *g_res = NULL;
static size_t g_rescnt = 0, g_rescap = 0;

static uint64_t hash_digits(const unsigned char *d, size_t len) {
    uint64_t h = 1469598103934665603ULL ^ (uint64_t)len;
    for (size_t i = 0; i < len; i++) {
        h ^= (uint64_t)(d[i] + 1);
        h *= 1099511628211ULL;
        h ^= h >> 29;
    }
    h *= 0x9E3779B97F4A7C15ULL;
    h ^= h >> 32;
    if (h == 0) h = 1;
    return h;
}

static void tab_insert_raw(uint64_t h) {
    size_t i = (size_t)(h & (g_tabcap - 1));
    while (g_tab[i] != 0) i = (i + 1) & (g_tabcap - 1);
    g_tab[i] = h;
}

static int tab_has(uint64_t h) {
    size_t i = (size_t)(h & (g_tabcap - 1));
    while (g_tab[i] != 0) {
        if (g_tab[i] == h) return 1;
        i = (i + 1) & (g_tabcap - 1);
    }
    return 0;
}

static void tab_add(uint64_t h) {
    if ((g_tabcnt + 1) * 2 > g_tabcap) {
        size_t oc = g_tabcap;
        uint64_t *old = g_tab;
        g_tabcap = oc ? oc * 2 : 1024;
        g_tab = (uint64_t *)calloc(g_tabcap, sizeof(uint64_t));
        for (size_t i = 0; i < oc; i++)
            if (old[i]) tab_insert_raw(old[i]);
        free(old);
    }
    tab_insert_raw(h);
    g_tabcnt++;
}

static void ensure_cap(size_t need) {
    if (need <= g_cap) return;
    size_t nc = g_cap ? g_cap * 2 : 256;
    while (nc < need) nc *= 2;
    g_cur = (unsigned char *)realloc(g_cur, nc);
    g_tmp = (unsigned char *)realloc(g_tmp, nc);
    g_cap = nc;
}

static void init_state(void) {
    ensure_cap(16);
    g_cur[0] = 1;
    g_len = 1;
    g_m = 1;
    tab_add(hash_digits(g_cur, g_len));
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (g_tab == NULL) init_state();
    size_t target = (size_t)n;
    while (g_rescnt < target) {
        /* cand = floor(cur/3) into g_tmp (big-endian digits) */
        unsigned rem = 0;
        size_t start = 0, tl = 0;
        for (size_t i = 0; i < g_len; i++) {
            unsigned v = rem * 10 + g_cur[i];
            unsigned q = v / 3;
            rem = v % 3;
            if (tl == 0 && q == 0) continue;
            g_tmp[tl++] = (unsigned char)q;
        }
        (void)start;
        int used = 1;
        uint64_t h = 0;
        if (tl > 0) {
            h = hash_digits(g_tmp, tl);
            used = tab_has(h);
        }
        if (!used) {
            memcpy(g_cur, g_tmp, tl);
            g_len = tl;
            g_m++;
            tab_add(h);
        } else {
            if (g_rescnt == g_rescap) {
                g_rescap = g_rescap ? g_rescap * 2 : 256;
                g_res = (size_t *)realloc(g_res, g_rescap * sizeof(size_t));
            }
            g_res[g_rescnt++] = g_m;
            ensure_cap(g_len + 2);
            g_cur[g_len++] = 0;
            g_m++;
            tab_add(hash_digits(g_cur, g_len));
        }
    }
    return (seq_t)g_res[target - 1];
}
