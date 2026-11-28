/*
 * A156988  Gisjwitj's sequence at EKG positions.
 * https://oeis.org/A156988
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = A090822(A064413(n)); computed by simulating the EKG
 *            sequence A064413, then Gijswijt's sequence A090822 (maximal
 *            end-repeat count)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ---- EKG sequence (A064413) state ---- */
static uint32_t *E_seq = NULL;
static size_t E_len = 0, E_cap = 0;
static unsigned char *E_used = NULL;
static uint32_t *E_spf = NULL;
static uint32_t *E_ptr = NULL;
static size_t E_lim = 0;

static void E_grow(size_t newlim)
{
    unsigned char *u = (unsigned char *)calloc(newlim + 1, 1);
    uint32_t *pt = (uint32_t *)calloc(newlim + 1, sizeof(uint32_t));
    uint32_t *sp = (uint32_t *)calloc(newlim + 1, sizeof(uint32_t));
    if (!u || !pt || !sp) exit(1);
    if (E_used) {
        memcpy(u, E_used, E_lim + 1);
        memcpy(pt, E_ptr, (E_lim + 1) * sizeof(uint32_t));
        free(E_used);
        free(E_ptr);
        free(E_spf);
    }
    E_used = u; E_ptr = pt; E_spf = sp;
    E_lim = newlim;
    for (size_t i = 2; i <= E_lim; i++) {
        if (E_spf[i] == 0) {
            for (size_t j = i; j <= E_lim; j += i)
                if (E_spf[j] == 0) E_spf[j] = (uint32_t)i;
        }
    }
}

static void E_push(uint32_t v)
{
    if (E_len >= E_cap) {
        E_cap = E_cap ? E_cap * 2 : 1024;
        E_seq = (uint32_t *)realloc(E_seq, E_cap * sizeof(uint32_t));
        if (!E_seq) exit(1);
    }
    E_seq[E_len++] = v;
}

static uint32_t ekg_term(size_t n)
{
    if (E_len == 0) {
        E_grow(4096);
        E_push(1); E_push(2);
        E_used[1] = E_used[2] = 1;
    }
    if (n > E_len && E_lim < 4 * n + 100) E_grow(4 * n + 100);
    while (E_len < n) {
        uint32_t prev = E_seq[E_len - 1];
        uint32_t best = 0;
        int ok = 1;
        uint32_t x = prev;
        while (x > 1) {
            uint32_t p = E_spf[x];
            while (x % p == 0) x /= p;
            uint32_t c = E_ptr[p] ? E_ptr[p] : p;
            while (c <= E_lim && E_used[c]) c += p;
            if (c > E_lim) { ok = 0; break; }
            E_ptr[p] = c;
            if (best == 0 || c < best) best = c;
        }
        if (!ok) { E_grow(E_lim * 2); continue; }
        E_used[best] = 1;
        E_push(best);
    }
    return E_seq[n - 1];
}

/* ---- Gijswijt sequence (A090822) state ---- */
static uint32_t *G_seq = NULL;
static size_t G_len = 0, G_cap = 0;

static void G_next(void)
{
    size_t len = G_len;
    if (len >= G_cap) {
        G_cap = G_cap ? G_cap * 2 : 1024;
        G_seq = (uint32_t *)realloc(G_seq, G_cap * sizeof(uint32_t));
        if (!G_seq) exit(1);
    }
    size_t last = len - 1;
    uint32_t best = 1;
    uint32_t lastv = G_seq[last];
    for (size_t p = 1; p * (best + 1) <= len; p++) {
        if (G_seq[last - p] != lastv) continue;
        size_t run = 1;
        while (run < len - p && G_seq[last - run] == G_seq[last - run - p]) run++;
        uint32_t k = (uint32_t)(run / p + 1);
        if (k > best) best = k;
    }
    G_seq[G_len++] = best;
}

static uint32_t gijswijt_term(size_t m)
{
    if (G_len == 0) {
        G_cap = 1024;
        G_seq = (uint32_t *)malloc(G_cap * sizeof(uint32_t));
        if (!G_seq) exit(1);
        G_seq[0] = 1;
        G_len = 1;
    }
    while (G_len < m) G_next();
    return G_seq[m - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint32_t m = ekg_term((size_t)n);
    return (seq_t)gijswijt_term((size_t)m);
}
