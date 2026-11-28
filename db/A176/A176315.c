/*
 * A176315  Partials sums of A007080.
 * https://oeis.org/A176315
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A007080(i), where A007080(i) (labeled
 *            Eulerian digraphs on i nodes) is counted by a transfer-matrix DP
 *            over the multiset of vertex balances
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 7, u64 n <= 9, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

#define EM_MAXN 40
#define EM_OFF 42

typedef struct { signed char v[EM_MAXN]; } em_key;

typedef struct {
    em_key *keys;
    seq_t *vals;
    unsigned char *used;
    size_t cap, cnt;
} em_tab;

static unsigned long long em_binom[EM_MAXN + 2][EM_MAXN + 2];
static bool em_binom_ready = false;

static void em_init_binom(void) {
    if (em_binom_ready) return;
    for (int i = 0; i < EM_MAXN + 2; i++) {
        em_binom[i][0] = 1;
        for (int j = 1; j <= i; j++)
            em_binom[i][j] = em_binom[i - 1][j - 1] + (j <= i - 1 ? em_binom[i - 1][j] : 0);
    }
    em_binom_ready = true;
}

static void em_tab_init(em_tab *t, size_t cap) {
    t->cap = cap;
    t->cnt = 0;
    t->keys = (em_key *)calloc(cap, sizeof(em_key));
    t->used = (unsigned char *)calloc(cap, 1);
    t->vals = mem_new(seq_t, cap);
}

static void em_tab_free(em_tab *t) {
    free(t->keys);
    free(t->used);
    mem_free(t->vals);
}

static size_t em_hash(const em_key *k, int m) {
    unsigned long long h = 1469598103934665603ULL;
    for (int i = 0; i < m; i++) {
        h ^= (unsigned char)k->v[i];
        h *= 1099511628211ULL;
    }
    h ^= h >> 29;
    return (size_t)h;
}

static void em_tab_add(em_tab *t, const em_key *k, int m, seq_t val);

static void em_tab_grow(em_tab *t, int m) {
    em_tab nt;
    em_tab_init(&nt, t->cap * 2);
    for (size_t i = 0; i < t->cap; i++)
        if (t->used[i]) em_tab_add(&nt, &t->keys[i], m, t->vals[i]);
    em_tab_free(t);
    *t = nt;
}

static void em_tab_add(em_tab *t, const em_key *k, int m, seq_t val) {
    if ((t->cnt + 1) * 2 > t->cap) em_tab_grow(t, m);
    size_t mask = t->cap - 1;
    size_t s = em_hash(k, m) & mask;
    while (t->used[s]) {
        if (memcmp(t->keys[s].v, k->v, (size_t)m) == 0) {
            t->vals[s] += val;
            return;
        }
        s = (s + 1) & mask;
    }
    t->used[s] = 1;
    t->keys[s] = *k;
    t->vals[s] = val;
    t->cnt++;
}

typedef struct {
    int ng;
    int gv[2 * EM_OFF + 1];
    int gc[2 * EM_OFF + 1];
    int newcnt[2 * EM_OFF + 3];
    int target;
    int m1;
    em_tab *next;
} em_ctx;

static void em_rec(em_ctx *c, int gi, int psum, seq_t w) {
    if (gi == c->ng) {
        if (psum != c->target) return;
        em_key key;
        memset(&key, 0, sizeof(key));
        int idx = 0;
        for (int val = -EM_OFF; val <= EM_OFF; val++) {
            int cn = c->newcnt[val + EM_OFF];
            if (cn > 0) {
                int av = val < 0 ? -val : val;
                if (av > c->m1 - 1) return;
                for (int j = 0; j < cn; j++) key.v[idx++] = (signed char)val;
            }
        }
        em_tab_add(c->next, &key, c->m1, w);
        return;
    }
    int val = c->gv[gi], cnt = c->gc[gi];
    for (int p = 0; p <= cnt; p++) {
        for (int q = 0; p + q <= cnt; q++) {
            int z = cnt - p - q;
            unsigned long long f = em_binom[cnt][p] * em_binom[cnt - p][q];
            f <<= z;
            c->newcnt[val - 1 + EM_OFF] += p;
            c->newcnt[val + 1 + EM_OFF] += q;
            c->newcnt[val + EM_OFF] += z;
            seq_t w2 = w * (seq_t)f;
            em_rec(c, gi + 1, psum + p - q, w2);
            c->newcnt[val - 1 + EM_OFF] -= p;
            c->newcnt[val + 1 + EM_OFF] -= q;
            c->newcnt[val + EM_OFF] -= z;
        }
    }
}

static seq_t em_eulerian(int n) {
    em_init_binom();
    em_tab cur;
    em_tab_init(&cur, 16);
    {
        em_key k;
        memset(&k, 0, sizeof(k));
        em_tab_add(&cur, &k, n, (seq_t)1);
    }
    for (int s = 0; s < n; s++) {
        int m = n - s;
        em_ctx *c = (em_ctx *)malloc(sizeof(em_ctx));
        em_tab next;
        em_tab_init(&next, 16);
        c->next = &next;
        c->m1 = m - 1;
        for (size_t i = 0; i < cur.cap; i++) {
            if (!cur.used[i]) continue;
            int cnt[2 * EM_OFF + 1];
            memset(cnt, 0, sizeof(cnt));
            for (int j = 0; j < m; j++) cnt[cur.keys[i].v[j] + EM_OFF]++;
            int d = cur.keys[i].v[0];
            cnt[d + EM_OFF]--;
            c->ng = 0;
            for (int val = -EM_OFF; val <= EM_OFF; val++) {
                if (cnt[val + EM_OFF] > 0) {
                    c->gv[c->ng] = val;
                    c->gc[c->ng] = cnt[val + EM_OFF];
                    c->ng++;
                }
            }
            memset(c->newcnt, 0, sizeof(c->newcnt));
            c->target = -d;
            em_rec(c, 0, 0, cur.vals[i]);
        }
        free(c);
        em_tab_free(&cur);
        cur = next;
    }
    seq_t res = 0;
    for (size_t i = 0; i < cur.cap; i++)
        if (cur.used[i]) res += cur.vals[i];
    em_tab_free(&cur);
    return res;
}

seq_t a(idx_t n) {
    static seq_t cache[EM_MAXN + 2];
    static bool have[EM_MAXN + 2];
    seq_t sum = 0;
    int lim = n > (idx_t)EM_MAXN ? EM_MAXN : (int)n;
    for (int i = 1; i <= lim; i++) {
        if (!have[i]) {
            cache[i] = em_eulerian(i);
            have[i] = true;
        }
        sum += cache[i];
    }
    return sum;
}
