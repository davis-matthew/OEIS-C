/*
 * A258937  Define f_i as the i-th iterate of A260187. a(n) is the least prime
 *          for which f_i(a(n)) is prime for all i such that 0 <= i < n and
 *          f_n(a(n)) is not prime.
 * https://oeis.org/A258937
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search, not a closed form. Let L[0] be the non-primes and L[m]
 *            the primes x with A260187(x) in L[m-1]. Write x = k*P_j + q,
 *            where P_j is the greatest primorial <= x, 1 <= k < prime(j+1)
 *            and 0 <= q < P_j. Each L[m] is generated lazily in increasing
 *            order by running over j, then k, then q in L[m-1]...
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 15, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef unsigned __int128 a258937_u128;

static const unsigned a258937_primes[27] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103
};
static a258937_u128 a258937_PR[27];
static int a258937_NPR = 0;
static bool a258937_inited = false;

typedef struct {
    a258937_u128 *d;
    size_t n, cap;
    int li;
    unsigned k;
    size_t i;
    bool dead;
} a258937_list;

static a258937_list a258937_L[64];

/* ---------- fast 64-bit Miller-Rabin (Montgomery) ---------- */
static inline uint64_t a258937_mm(uint64_t a, uint64_t b, uint64_t n, uint64_t nneg)
{
    a258937_u128 t = (a258937_u128)a * b;
    uint64_t m = (uint64_t)t * nneg;
    a258937_u128 mn = (a258937_u128)m * n;
    uint64_t carry = ((uint64_t)t != 0) ? 1 : 0;
    a258937_u128 s = (a258937_u128)(uint64_t)(t >> 64) + (uint64_t)(mn >> 64) + carry;
    if (s >= n) s -= n;
    return (uint64_t)s;
}

static bool a258937_mr_base(uint64_t n, uint64_t nneg, uint64_t one, uint64_t r2,
                            uint64_t d, int s, uint64_t a)
{
    a %= n;
    if (a == 0) return true;
    uint64_t x = a258937_mm(a, r2, n, nneg);
    uint64_t y = one;
    uint64_t e = d;
    while (e) {
        if (e & 1) y = a258937_mm(y, x, n, nneg);
        x = a258937_mm(x, x, n, nneg);
        e >>= 1;
    }
    uint64_t m1 = n - one;
    if (y == one || y == m1) return true;
    for (int t = 1; t < s; t++) {
        y = a258937_mm(y, y, n, nneg);
        if (y == m1) return true;
        if (y == one) return false;
    }
    return false;
}

static bool a258937_isprime64(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    if (n % 3 == 0) return n == 3;
    if (n % 5 == 0) return n == 5;
    if (n % 7 == 0) return n == 7;
    if (n < 121) return true;
    uint64_t inv = n;
    for (int t = 0; t < 5; t++) inv *= 2 - n * inv;
    uint64_t nneg = (uint64_t)0 - inv;
    uint64_t one = ((uint64_t)0 - n) % n;
    uint64_t r2 = (uint64_t)(((a258937_u128)one * one) % n);
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    static const uint64_t b1[3] = {2, 7, 61};
    static const uint64_t b2[4] = {2, 13, 23, 1662803};
    static const uint64_t b3[7] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    const uint64_t *b;
    int nb;
    if (n < 4759123141ULL) { b = b1; nb = 3; }
    else if (n < 1122004669633ULL) { b = b2; nb = 4; }
    else { b = b3; nb = 7; }
    for (int j = 0; j < nb; j++)
        if (!a258937_mr_base(n, nneg, one, r2, d, s, b[j])) return false;
    return true;
}

/* ---------- 128-bit Miller-Rabin (overflow-safe) ---------- */
static inline a258937_u128 a258937_addm(a258937_u128 x, a258937_u128 y, a258937_u128 m)
{
    /* x, y < m */
    return (x >= m - y) ? x - (m - y) : x + y;
}

static a258937_u128 a258937_mulm(a258937_u128 a, a258937_u128 b, a258937_u128 m)
{
    a258937_u128 r = 0;
    a %= m;
    b %= m;
    while (b) {
        if (b & 1) r = a258937_addm(r, a, m);
        a = a258937_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static a258937_u128 a258937_powm(a258937_u128 b, a258937_u128 e, a258937_u128 m)
{
    a258937_u128 r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = a258937_mulm(r, b, m);
        b = a258937_mulm(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool a258937_isprime128(a258937_u128 n)
{
    static const unsigned sp[25] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,
                                    53,59,61,67,71,73,79,83,89,97};
    for (int j = 0; j < 25; j++)
        if (n % sp[j] == 0) return n == sp[j];
    a258937_u128 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int j = 0; j < 20; j++) {
        a258937_u128 y = a258937_powm(sp[j], d, n);
        if (y == 1 || y == n - 1) continue;
        bool ok = false;
        for (int t = 1; t < s; t++) {
            y = a258937_mulm(y, y, n);
            if (y == n - 1) { ok = true; break; }
            if (y == 1) break;
        }
        if (!ok) return false;
    }
    return true;
}

static bool a258937_isp(a258937_u128 x)
{
    if ((x >> 64) == 0) return a258937_isprime64((uint64_t)x);
    return a258937_isprime128(x);
}

/* ---------- lazy sorted lists ---------- */
static void a258937_init(void)
{
    if (a258937_inited) return;
    a258937_u128 p = 1;
    a258937_u128 maxv = ~(a258937_u128)0;
    a258937_NPR = 0;
    for (int j = 0; j < 27; j++) {
        if (p > maxv / a258937_primes[j]) break;
        p *= a258937_primes[j];
        a258937_PR[j] = p;
        a258937_NPR = j + 1;
    }
    for (int m = 0; m < 64; m++) {
        a258937_L[m].d = NULL;
        a258937_L[m].n = 0;
        a258937_L[m].cap = 0;
        a258937_L[m].li = 0;
        a258937_L[m].k = 1;
        a258937_L[m].i = 0;
        a258937_L[m].dead = false;
    }
    a258937_inited = true;
}

static bool a258937_push(a258937_list *v, a258937_u128 x)
{
    if (v->n == v->cap) {
        size_t nc = v->cap ? v->cap * 2 : 64;
        a258937_u128 *nd = (a258937_u128 *)realloc(v->d, nc * sizeof(a258937_u128));
        if (nd == NULL) return false;
        v->d = nd;
        v->cap = nc;
    }
    v->d[v->n++] = x;
    return true;
}

static bool a258937_ext(int m)
{
    a258937_list *Lm = &a258937_L[m];
    if (Lm->dead) return false;
    if (m == 0) {
        a258937_u128 x = Lm->n ? Lm->d[Lm->n - 1] + 1 : 0;
        while (a258937_isp(x)) x++;
        if (!a258937_push(Lm, x)) { Lm->dead = true; return false; }
        return true;
    }
    a258937_list *Q = &a258937_L[m - 1];
    for (;;) {
        if (Lm->li + 1 >= a258937_NPR) { Lm->dead = true; return false; }
        a258937_u128 P = a258937_PR[Lm->li];
        unsigned r = a258937_primes[Lm->li + 1];
        if (Lm->k >= r) { Lm->li++; Lm->k = 1; Lm->i = 0; continue; }
        if (Q->n <= Lm->i && !a258937_ext(m - 1)) {
            if (Lm->i == 0) { Lm->dead = true; return false; }
            Lm->k++; Lm->i = 0;
            continue;
        }
        a258937_u128 q = Q->d[Lm->i];
        if (q >= P) {
            if (Lm->i == 0) { Lm->li++; Lm->k = 1; }
            else { Lm->k++; Lm->i = 0; }
            continue;
        }
        Lm->i++;
        a258937_u128 c = (a258937_u128)Lm->k * P + q;
        if (a258937_isp(c)) {
            if (!a258937_push(Lm, c)) { Lm->dead = true; return false; }
            return true;
        }
    }
}

seq_t a(idx_t n)
{
    if (n < 1 || n >= 63) return (seq_t)0;
    a258937_init();
    int N = (int)n;
    if (a258937_L[N].n == 0 && !a258937_ext(N)) return (seq_t)0;
    a258937_u128 v = a258937_L[N].d[0];
    uint64_t hi = (uint64_t)(v >> 64);
    uint64_t lo = (uint64_t)v;
    if (hi == 0) return (seq_t)lo;
    seq_t x = (seq_t)hi;
    x = x * 4294967296ULL;
    x = x * 4294967296ULL;
    x = x + (seq_t)lo;
    return x;
}
