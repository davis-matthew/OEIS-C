/*
 * A334094  Primes p for which A329697(p) == 4.
 * https://oeis.org/A334094
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. a(n) is the n-th smallest prime p
 *            with A329697(p) = 4, i.e. A329697(p-1) = 3. Every number is
 *            2^j*o with o odd, and A329697(2^j*o) = A329697(o). The code
 *            builds the odd numbers of depth 1, 2, 3 by walking k -> k -
 *            k/P(k) backwards from 1, where P(k) is the largest prime...
 * Range:     u8 n <= 19, u16 n <= 126, u32 n <= 330, u64 n <= 330,
 *            u128 n <= 330, big any n
 * Validated: full, pass, 330 terms through n = 330 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    uint64_t v;
    uint64_t pr[16];
    int ex[16];
    int np;
} A334094_node;

typedef struct { A334094_node *v; size_t n, cap; } A334094_nvec;

static void A334094_npush(A334094_nvec *s, const A334094_node *x)
{
    if (s->n == s->cap) {
        s->cap = s->cap ? s->cap * 2 : 64;
        s->v = (A334094_node *)realloc(s->v, s->cap * sizeof(A334094_node));
    }
    s->v[s->n++] = *x;
}

static uint64_t A334094_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((unsigned __int128)a * b % m);
}

static bool A334094_isprime(uint64_t n)
{
    static const uint64_t sp[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = 1, b = sp[i] % n, e = d;
        while (e) {
            if (e & 1) x = A334094_mulmod(x, b, n);
            b = A334094_mulmod(b, b, n);
            e >>= 1;
        }
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A334094_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static int A334094_ncmp(const void *a, const void *b)
{
    uint64_t x = ((const A334094_node *)a)->v, y = ((const A334094_node *)b)->v;
    return x < y ? -1 : (x > y);
}

static int A334094_ucmp(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return x < y ? -1 : (x > y);
}

/* odd predecessors of every node in cur, deduplicated */
static A334094_nvec A334094_level(const A334094_nvec *cur)
{
    const unsigned __int128 L = (unsigned __int128)UINT64_MAX;
    A334094_nvec out = {0, 0, 0};
    for (size_t i = 0; i < cur->n; i++) {
        const A334094_node *nd = &cur->v[i];
        int e[16];
        for (int t = 0; t < nd->np; t++) e[t] = 0;
        for (;;) {
            uint64_t d = 1, maxrem = 1;
            for (int t = 0; t < nd->np; t++) {
                for (int u = 0; u < e[t]; u++) d *= nd->pr[t];
                if (e[t] < nd->ex[t] && nd->pr[t] > maxrem) maxrem = nd->pr[t];
            }
            uint64_t q = nd->v / d;
            for (int b = 1; b < 64; b++) {
                unsigned __int128 P = ((unsigned __int128)d << b) + 1;
                if (P > L) break;
                unsigned __int128 nv = (unsigned __int128)q * P;
                if (nv > L) break;
                uint64_t p = (uint64_t)P;
                if (p < maxrem) continue;
                if (!A334094_isprime(p)) continue;
                A334094_node nn;
                nn.v = (uint64_t)nv;
                nn.np = 0;
                bool merged = false;
                for (int t = 0; t < nd->np; t++) {
                    int r = nd->ex[t] - e[t];
                    if (nd->pr[t] == p) { r++; merged = true; }
                    if (r > 0) {
                        nn.pr[nn.np] = nd->pr[t];
                        nn.ex[nn.np++] = r;
                    }
                }
                if (!merged) { nn.pr[nn.np] = p; nn.ex[nn.np++] = 1; }
                A334094_npush(&out, &nn);
            }
            /* next divisor exponent vector */
            int t = 0;
            while (t < nd->np && e[t] == nd->ex[t]) { e[t] = 0; t++; }
            if (t == nd->np) break;
            e[t]++;
        }
    }
    if (out.n > 0) {
        qsort(out.v, out.n, sizeof(A334094_node), A334094_ncmp);
        size_t w = 0;
        for (size_t i = 0; i < out.n; i++)
            if (w == 0 || out.v[w - 1].v != out.v[i].v) out.v[w++] = out.v[i];
        out.n = w;
    }
    return out;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = 0;
    static size_t cnt = 0;
    static bool done = false;
    if (!done) {
        A334094_nvec cur = {0, 0, 0};
        A334094_node one;
        one.v = 1; one.np = 0;
        A334094_npush(&cur, &one);
        for (int lvl = 0; lvl < 3; lvl++) {
            A334094_nvec nxt = A334094_level(&cur);
            free(cur.v);
            cur = nxt;
        }
        size_t cap = 64;
        terms = (uint64_t *)malloc(cap * sizeof(uint64_t));
        for (size_t i = 0; i < cur.n; i++) {
            uint64_t o = cur.v[i].v;
            for (int j = 1; j < 64; j++) {
                unsigned __int128 P = ((unsigned __int128)o << j) + 1;
                if (P > (unsigned __int128)UINT64_MAX) break;
                if (!A334094_isprime((uint64_t)P)) continue;
                if (cnt == cap) {
                    cap *= 2;
                    terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
                }
                terms[cnt++] = (uint64_t)P;
            }
        }
        free(cur.v);
        if (cnt > 0) qsort(terms, cnt, sizeof(uint64_t), A334094_ucmp);
        done = true;
    }
    if (n < 1 || (size_t)n > cnt) return (seq_t)0;
    return (seq_t)terms[n - 1];
}
