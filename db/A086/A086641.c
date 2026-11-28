/*
 * A086641  Permanents of the character tables that appear in A085805.
 * https://oeis.org/A086641
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, more
 * Formula:   a(n) = permanent of the character table of the dihedral group of
 *            order 16*(n-1)+4 (a 2-dim-character block of cos values plus 4
 *            linear rows). Computed exactly by Ryser inclusion-exclusion over
 *            paired conjugacy classes (j, K-j) modulo large primes p = 1 (mod
 *            2K), followed by CRT
 * Range:     i8 n <= 1, i16 n <= 3, i32 n <= 4, i64 n <= 7, i128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef unsigned __int128 A086641_u128;

static uint64_t A086641_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((A086641_u128)a * b % m);
}

static uint64_t A086641_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A086641_mulmod(r, b, m);
        b = A086641_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A086641_isprime(uint64_t n)
{
    static const uint64_t bs[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    int i;
    uint64_t d;
    int s = 0;
    if (n < 2) return false;
    for (i = 0; i < 12; i++) {
        if (n % bs[i] == 0) return n == bs[i];
    }
    d = n - 1;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 12; i++) {
        uint64_t x = A086641_powmod(bs[i], d, n);
        int r;
        bool comp = true;
        if (x == 1 || x == n - 1) continue;
        for (r = 1; r < s; r++) {
            x = A086641_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

typedef struct {
    uint64_t p, ninv;
    int J, nr;
    const uint64_t *tab;
    uint64_t rs[64];
    uint64_t *G;
} A086641_ctx;

static inline uint64_t A086641_mont(const A086641_ctx *c, uint64_t a, uint64_t b)
{
    A086641_u128 t = (A086641_u128)a * b;
    uint64_t mm = (uint64_t)t * c->ninv;
    A086641_u128 s = t + (A086641_u128)mm * c->p;
    uint64_t r = (uint64_t)(s >> 64);
    if (r >= c->p) r -= c->p;
    return r;
}

static void A086641_dfs(A086641_ctx *c, int j, uint32_t U, int par, uint64_t w)
{
    int r, nr = c->nr;
    uint64_t p = c->p;
    if (j == c->J) {
        uint64_t acc = w;
        for (r = 0; r < nr; r++) acc = A086641_mont(c, acc, c->rs[r]);
        if (par == 0) {
            c->G[U] += acc;
            if (c->G[U] >= p) c->G[U] -= p;
        } else {
            c->G[U] += p - acc;
            if (c->G[U] >= p) c->G[U] -= p;
        }
        return;
    }
    {
        const uint64_t *a = c->tab + (size_t)j * nr;
        uint64_t w2 = w * 2;
        if (w2 >= p) w2 -= p;
        A086641_dfs(c, j + 1, U, par, w);
        for (r = 0; r < nr; r++) c->rs[r] += a[r];
        A086641_dfs(c, j + 1, U | (1u << j), par ^ 1, w2);
        for (r = 0; r < nr; r++) c->rs[r] += a[r];
        A086641_dfs(c, j + 1, U | (1u << j), par, w);
        for (r = 0; r < nr; r++) c->rs[r] -= 2 * a[r];
    }
}

/* compute table P[S] = sum_{U subset S} G[U] times correction, for row set */
static uint64_t *A086641_table(uint64_t p, uint64_t ninv, uint64_t R1, int J,
                               const int *rows, int nr, const uint64_t *pw, long long K2)
{
    A086641_ctx c;
    size_t sz = (size_t)1 << J;
    uint64_t *tab = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)J * (nr > 0 ? nr : 1)));
    uint64_t *G = (uint64_t *)calloc(sz, sizeof(uint64_t));
    int j, r, b;
    size_t S;
    uint64_t corr;
    for (j = 0; j < J; j++) {
        for (r = 0; r < nr; r++) {
            int h = rows[r];
            uint64_t v;
            if (h == -1) v = 1;
            else if (h == -2) v = (j & 1) ? p - 1 : 1;
            else {
                long long e = ((long long)h * j) % K2;
                v = pw[e] + pw[(K2 - e) % K2];
                if (v >= p) v -= p;
            }
            tab[(size_t)j * nr + r] = v;
        }
    }
    c.p = p; c.ninv = ninv; c.J = J; c.nr = nr; c.tab = tab; c.G = G;
    for (r = 0; r < 64; r++) c.rs[r] = 0;
    A086641_dfs(&c, 0, 0, 0, 1);
    for (b = 0; b < J; b++) {
        for (S = 0; S < sz; S++) {
            if (S & ((size_t)1 << b)) {
                G[S] += G[S ^ ((size_t)1 << b)];
                if (G[S] >= p) G[S] -= p;
            }
        }
    }
    corr = A086641_powmod(R1, (uint64_t)nr, p);
    for (S = 0; S < sz; S++) G[S] = A086641_mulmod(G[S], corr, p);
    free(tab);
    return G;
}

static uint64_t A086641_rest(uint64_t p, uint64_t ninv, uint64_t R1, int J,
                             const int *plus, int np, const int *minus, int nm,
                             const uint64_t *pw, long long K2)
{
    uint64_t *PA = A086641_table(p, ninv, R1, J, plus, np, pw, K2);
    uint64_t *PB = A086641_table(p, ninv, R1, J, minus, nm, pw, K2);
    size_t sz = (size_t)1 << J, S, full = sz - 1;
    int sa = np / 2;
    uint64_t tot = 0;
    for (S = 0; S < sz; S++) {
        int pc = 0;
        size_t x = S;
        uint64_t v;
        while (x) { pc += (int)(x & 1); x >>= 1; }
        if (pc != sa) continue;
        v = A086641_mulmod(PA[S], PB[full ^ S], p);
        if ((J - sa) & 1) v = (p - v) % p;
        tot += v;
        if (tot >= p) tot -= p;
    }
    free(PA);
    free(PB);
    return tot;
}

static uint64_t A086641_residue(long long K, uint64_t p)
{
    long long K2 = 2 * K;
    int J = (int)((K + 1) / 2);
    uint64_t *pw = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)K2);
    uint64_t omega = 0, g, inv, ninv, R1;
    long long qs[64], t = K2, q;
    int nq = 0, i, np, nm, nev, nod;
    int plus[64], minus[64];
    uint64_t Ra, Rb;
    int h;

    for (q = 2; q * q <= t; q++) {
        if (t % q == 0) {
            qs[nq++] = q;
            while (t % q == 0) t /= q;
        }
    }
    if (t > 1) qs[nq++] = t;
    for (g = 2;; g++) {
        bool ok = true;
        omega = A086641_powmod(g, (p - 1) / (uint64_t)K2, p);
        for (i = 0; i < nq; i++) {
            if (A086641_powmod(omega, (uint64_t)(K2 / qs[i]), p) == 1) { ok = false; break; }
        }
        if (ok) break;
    }
    pw[0] = 1;
    for (i = 1; i < K2; i++) pw[i] = A086641_mulmod(pw[i - 1], omega, p);

    inv = p;
    for (i = 0; i < 6; i++) inv *= 2 - p * inv;
    ninv = (uint64_t)0 - inv;
    R1 = (uint64_t)(((A086641_u128)1 << 64) % p);

    nev = 0; nod = 0;
    {
        int ev[64], od[64];
        for (h = 1; h <= K - 1; h++) {
            if (h & 1) od[nod++] = h; else ev[nev++] = h;
        }
        /* case a: rows triv,sign go to reflections (factor -2) */
        np = 0; nm = 0;
        for (i = 0; i < nev; i++) plus[np++] = ev[i];
        minus[nm++] = -2; minus[nm++] = -2;
        for (i = 0; i < nod; i++) minus[nm++] = od[i];
        Ra = A086641_rest(p, ninv, R1, J, plus, np, minus, nm, pw, K2);
        /* case b: rows chi3,chi4 go to reflections (factor +2) */
        np = 0; nm = 0;
        plus[np++] = -1; plus[np++] = -1;
        for (i = 0; i < nev; i++) plus[np++] = ev[i];
        for (i = 0; i < nod; i++) minus[nm++] = od[i];
        Rb = A086641_rest(p, ninv, R1, J, plus, np, minus, nm, pw, K2);
    }
    free(pw);
    return (2 * Rb + 2 * (p - Ra)) % p;
}

static void A086641_garner(int t, const uint64_t *pr, const uint64_t *r, uint64_t *v)
{
    int i, j;
    for (i = 0; i < t; i++) {
        uint64_t u = r[i] % pr[i];
        for (j = 0; j < i; j++) {
            uint64_t vj = v[j] % pr[i];
            u = (u + pr[i] - vj) % pr[i];
            u = A086641_mulmod(u, A086641_powmod(pr[j] % pr[i], pr[i] - 2, pr[i]), pr[i]);
        }
        v[i] = u;
    }
}

static seq_t A086641_horner(int t, const uint64_t *pr, const uint64_t *v)
{
    seq_t acc = (seq_t)0;
    int i;
    if (t < 1) return acc;
    acc = (seq_t)v[t - 1];
    for (i = t - 2; i >= 0; i--) {
        if (acc != 0) acc = acc * (seq_t)pr[i];
        acc += (seq_t)v[i];
    }
    return acc;
}

seq_t a(idx_t n)
{
    static seq_t cache[32];
    static bool have[32];
    long long K = 4 * ((long long)n - 1) + 1;
    long long K2 = 2 * K;
    uint64_t pr[40], res[40], nres[40], v[40];
    uint64_t cand;
    int t = 0, i;
    seq_t out;

    if (n < 32 && have[n]) return cache[n];

    cand = (((uint64_t)1 << 58) - 1) / (uint64_t)K2 * (uint64_t)K2 + 1;
    if (cand >= ((uint64_t)1 << 58)) cand -= (uint64_t)K2;

    for (;;) {
        while (!A086641_isprime(cand)) cand -= (uint64_t)K2;
        pr[t] = cand;
        res[t] = A086641_residue(K, cand);
        cand -= (uint64_t)K2;
        t++;
        if (t >= 2) {
            A086641_garner(t, pr, res, v);
            if (v[t - 1] == 0) {
                out = A086641_horner(t, pr, v);
                break;
            }
            for (i = 0; i < t; i++) nres[i] = (pr[i] - res[i] % pr[i]) % pr[i];
            A086641_garner(t, pr, nres, v);
            if (v[t - 1] == 0) {
                out = A086641_horner(t, pr, v);
                out = -out;
                break;
            }
        }
        if (t >= 38) { out = (seq_t)0; break; }
    }
    if (n < 32) { cache[n] = out; have[n] = true; }
    return out;
}
