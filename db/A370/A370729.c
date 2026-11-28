/*
 * A370729  a(n) is the number of distinct length-n blocks occurring in the
 *          characteristic sequence of A228082.
 * https://oeis.org/A370729
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, more, hard
 * Formula:   no closed form; computed by search. Count the distinct length-n
 *            * windows of b = characteristic sequence of A228082 = {k +
 *            s2(k)}. * Near any boundary A*2^M (A odd) the sequence is
 *            locally S U (M-2-S), * relative to A*2^M + s2(A), where S =
 *            A228082 U {0}. So every window is either * a window of t...
 * Range:     u8 n <= 10, u16 n <= 10, u32 n <= 10, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A370729_INF ((int64_t)1 << 60)

typedef struct {
    unsigned char *data;
    int64_t *pos;
    unsigned char *real;
    size_t cnt, cap;
    size_t *ht;
    size_t htcap;
    size_t n;
} a370729_ws;

static uint64_t a370729_hash(const unsigned char *w, size_t n)
{
    uint64_t h = 1469598103934665603ULL;
    for (size_t i = 0; i < n; i++) { h ^= w[i]; h *= 1099511628211ULL; }
    return h;
}

static void a370729_rehash(a370729_ws *s, size_t newcap)
{
    free(s->ht);
    s->htcap = newcap;
    s->ht = (size_t *)malloc(newcap * sizeof(size_t));
    if (!s->ht) exit(1);
    for (size_t i = 0; i < newcap; i++) s->ht[i] = SIZE_MAX;
    for (size_t i = 0; i < s->cnt; i++) {
        size_t h = (size_t)(a370729_hash(s->data + i * s->n, s->n) & (newcap - 1));
        while (s->ht[h] != SIZE_MAX) h = (h + 1) & (newcap - 1);
        s->ht[h] = i;
    }
}

static size_t a370729_find(const a370729_ws *s, const unsigned char *w)
{
    size_t h = (size_t)(a370729_hash(w, s->n) & (s->htcap - 1));
    while (s->ht[h] != SIZE_MAX) {
        size_t i = s->ht[h];
        if (memcmp(s->data + i * s->n, w, s->n) == 0) return i;
        h = (h + 1) & (s->htcap - 1);
    }
    return SIZE_MAX;
}

static size_t a370729_add(a370729_ws *s, const unsigned char *w, int64_t pos, unsigned char real)
{
    if (s->cnt == s->cap) {
        s->cap = s->cap ? 2 * s->cap : 64;
        s->data = (unsigned char *)realloc(s->data, s->cap * s->n);
        s->pos = (int64_t *)realloc(s->pos, s->cap * sizeof(int64_t));
        s->real = (unsigned char *)realloc(s->real, s->cap);
        if (!s->data || !s->pos || !s->real) exit(1);
    }
    size_t i = s->cnt++;
    memcpy(s->data + i * s->n, w, s->n);
    s->pos[i] = pos;
    s->real[i] = real;
    if (2 * s->cnt > s->htcap) a370729_rehash(s, 2 * s->htcap);
    else {
        size_t h = (size_t)(a370729_hash(w, s->n) & (s->htcap - 1));
        while (s->ht[h] != SIZE_MAX) h = (h + 1) & (s->htcap - 1);
        s->ht[h] = i;
    }
    return i;
}

static uint64_t a370729_count(size_t nn)
{
    size_t N = 65536 + 2 * nn;
    unsigned char *b = (unsigned char *)calloc(N, 1);
    if (!b) exit(1);
    for (uint64_t k = 0; k < (uint64_t)N; k++) {
        uint64_t v = k + (uint64_t)__builtin_popcountll(k);
        if (v < (uint64_t)N) b[v] = 1;
    }

    a370729_ws s;
    s.data = NULL; s.pos = NULL; s.real = NULL; s.cnt = 0; s.cap = 0;
    s.ht = NULL; s.n = nn;
    a370729_rehash(&s, 1024);

    unsigned char *w = (unsigned char *)malloc(nn);
    if (!w) exit(1);

    /* prefix windows with last occurrence */
    for (size_t p = 0; p + nn <= N; p++) {
        size_t idx = a370729_find(&s, b + p);
        if (idx == SIZE_MAX) a370729_add(&s, b + p, (int64_t)p, 1);
        else s.pos[idx] = (int64_t)p;
    }
    /* zero-padded windows at negative positions (inputs only) */
    for (size_t q = 1; q < nn; q++) {
        memset(w, 0, q);
        memcpy(w + q, b, nn - q);
        if (a370729_find(&s, w) == SIZE_MAX) a370729_add(&s, w, -(int64_t)q, 0);
    }

    bool changed = true;
    while (changed) {
        changed = false;
        for (size_t i = 0; i < s.cnt; i++) {
            for (size_t j = 0; j < s.cnt; j++) {
                int64_t p1 = s.pos[i], p2 = s.pos[j];
                int64_t M = p1 + p2 + (int64_t)nn + 1;
                if (M < 1) continue;
                int64_t np;
                if (M < 61) {
                    int64_t pw = (int64_t)1 << M;
                    if (pw < p1 + (int64_t)nn || pw < M + (int64_t)nn) continue;
                    np = pw + 1 + p1;
                    if (np > A370729_INF) np = A370729_INF;
                } else np = A370729_INF;
                const unsigned char *x = s.data + i * nn;
                const unsigned char *y = s.data + j * nn;
                for (size_t k = 0; k < nn; k++) w[k] = (unsigned char)(x[k] | y[nn - 1 - k]);
                size_t idx = a370729_find(&s, w);
                if (idx == SIZE_MAX) {
                    a370729_add(&s, w, np, 1);
                    changed = true;
                } else {
                    if (!s.real[idx]) { s.real[idx] = 1; changed = true; }
                    if (np > s.pos[idx]) { s.pos[idx] = np; changed = true; }
                }
            }
        }
    }

    uint64_t d = 0;
    for (size_t i = 0; i < s.cnt; i++) if (s.real[i]) d++;
    free(w); free(b);
    free(s.data); free(s.pos); free(s.real); free(s.ht);
    return d;
}

seq_t a(idx_t n)
{
    static uint64_t cache[4096];
    static bool have[4096];
    if (n == 0) return (seq_t)1;
    if (n < 4096 && have[n]) return (seq_t)cache[n];
    uint64_t d = a370729_count((size_t)n);
    if (n < 4096) { cache[n] = d; have[n] = true; }
    return (seq_t)d;
}
