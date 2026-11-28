/*
 * A027530  Third column of A027516.
 * https://oeis.org/A027530
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = S(3)/gcd(S(1),...,S(n)), where S(j) = Sum_{k=j..n}
 *            T(n,k)*T(k,j)*L/p(k), T = A008284, p = A000041 and L =
 *            lcm(p(1),...,p(n)). This is the numerator of entry (n,3) of B^2,
 *            with B[i,j] = T(i,j)/p(i), when row n of A027516 is written over
 *            its common denominator. T(n,k) = T(n-1,k-1) + T(n-k,k)...
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 18, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A027530_gcd(seq_t x, seq_t y)
{
    while (y != 0) { seq_t t = x % y; x = y; y = t; }
    return x;
}

static uint64_t A027530_mulm(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A027530_powm(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A027530_mulm(r, b, m);
        b = A027530_mulm(b, b, m);
        e >>= 1;
    }
    return r;
}

static uint64_t A027530_inv(uint64_t a, uint64_t m)
{
    __int128 t = 0, nt = 1, r = (__int128)m, nr = (__int128)(a % m);
    while (nr != 0) {
        __int128 q = r / nr, tmp;
        tmp = t - q * nt; t = nt; nt = tmp;
        tmp = r - q * nr; r = nr; nr = tmp;
    }
    if (t < 0) t += (__int128)m;
    return (uint64_t)t;
}

/* 0 when seq_t is unbounded, else its bit width */
static int A027530_width(void)
{
    seq_t x = 1;
    int b = 0;
    while (b < 300) {
        x = x * 2;
        b++;
        if (x == 0) return b;
    }
    return 0;
}

static seq_t A027530_exact(size_t N)
{
    size_t W = N + 1;
    seq_t *T = mem_new(seq_t, W * W);
    seq_t *P = mem_new(seq_t, W);
    T[0] = 1;
    for (size_t r = 1; r <= N; ++r)
        for (size_t k = 1; k <= r; ++k)
            T[r * W + k] = T[(r - 1) * W + (k - 1)] + T[(r - k) * W + k];
    seq_t L = 1;
    for (size_t k = 1; k <= N; ++k) {
        seq_t s = 0;
        for (size_t j = 1; j <= k; ++j) s = s + T[k * W + j];
        P[k] = s;
        seq_t g = A027530_gcd(L, s);
        L = (L / g) * s;
    }
    for (size_t k = 1; k <= N; ++k) P[k] = L / P[k];
    seq_t G = 0, S3 = 0;
    for (size_t j = 1; j <= N; ++j) {
        seq_t S = 0;
        for (size_t k = j; k <= N; ++k)
            S = S + T[N * W + k] * T[k * W + j] * P[k];
        G = A027530_gcd(G, S);
        if (j == 3) S3 = S;
    }
    seq_t res = S3 / G;
    mem_free(T);
    mem_free(P);
    return res;
}

#define A027530_MAXQ 4096

static seq_t A027530_modular(size_t N, int wbits)
{
    size_t W = N + 1;
    uint64_t *P = (uint64_t *)calloc(W, sizeof(uint64_t));
    uint64_t *T = (uint64_t *)calloc(W * W, sizeof(uint64_t));
    uint64_t *Wk = (uint64_t *)calloc(W, sizeof(uint64_t));
    uint64_t *qs = (uint64_t *)calloc(A027530_MAXQ, sizeof(uint64_t));
    int *E = (int *)calloc(A027530_MAXQ, sizeof(int));
    int *vN = (int *)calloc(A027530_MAXQ, sizeof(int));
    int *Gq = (int *)calloc(A027530_MAXQ, sizeof(int));
    size_t nq = 0;

    P[0] = 1;
    for (size_t i = 1; i <= N; ++i)
        for (size_t j = i; j <= N; ++j) P[j] += P[j - i];
    T[0] = 1;
    for (size_t r = 1; r <= N; ++r)
        for (size_t k = 1; k <= r; ++k)
            T[r * W + k] = T[(r - 1) * W + (k - 1)] + T[(r - k) * W + k];

    for (size_t k = 1; k <= N; ++k) {
        uint64_t x = P[k];
        uint64_t d = 2;
        while (x > 1) {
            uint64_t q;
            int c = 0;
            if (d * d > x) { q = x; x = 1; c = 1; }
            else {
                if (x % d != 0) { d++; continue; }
                q = d;
                while (x % d == 0) { x /= d; c++; }
                d++;
            }
            size_t idx = 0;
            while (idx < nq && qs[idx] != q) idx++;
            if (idx == nq) { qs[nq] = q; E[nq] = 0; vN[nq] = 0; nq++; }
            if (c > E[idx]) E[idx] = c;
            if (k == N) vN[idx] = c;
        }
    }

    for (size_t qi = 0; qi < nq; ++qi) {
        uint64_t q = qs[qi];
        int e = E[qi] + vN[qi];
        uint64_t m = 1;
        for (int t = 0; t < e; ++t) m *= q;
        uint64_t Lq = 1 % m;
        for (size_t ri = 0; ri < nq; ++ri)
            if (ri != qi) Lq = A027530_mulm(Lq, A027530_powm(qs[ri], (uint64_t)E[ri], m), m);
        for (size_t k = 1; k <= N; ++k) {
            uint64_t x = P[k];
            int v = 0;
            while (x % q == 0) { x /= q; v++; }
            uint64_t w = A027530_mulm(Lq, A027530_powm(q, (uint64_t)(E[qi] - v), m), m);
            Wk[k] = A027530_mulm(w, A027530_inv(x % m, m), m);
        }
        int g = e;
        for (size_t j = 1; j <= N && g > 0; ++j) {
            uint64_t S = 0;
            for (size_t k = j; k <= N; ++k) {
                uint64_t t = A027530_mulm(T[N * W + k] % m, T[k * W + j] % m, m);
                t = A027530_mulm(t, Wk[k], m);
                S = (uint64_t)(((unsigned __int128)S + t) % m);
            }
            int v = 0;
            while (v < e && S % q == 0) { S /= q; v++; }
            if (v < g) g = v;
        }
        Gq[qi] = g;
    }

    static const uint64_t cand[12] = {
        2147483647ULL, 2147483629ULL, 2147483587ULL, 2147483579ULL,
        2147483563ULL, 2147483549ULL, 2147483543ULL, 2147483497ULL,
        2147483489ULL, 2147483477ULL, 2147483423ULL, 2147483399ULL };
    int need = wbits / 31 + 1;
    uint64_t rs[12], vs[12];
    int cnt = 0;
    for (int ci = 0; ci < 12 && cnt < need; ++ci) {
        uint64_t r = cand[ci];
        int bad = 0;
        for (size_t qi = 0; qi < nq; ++qi) if (qs[qi] == r) bad = 1;
        if (bad) continue;
        uint64_t L = 1;
        for (size_t qi = 0; qi < nq; ++qi)
            L = A027530_mulm(L, A027530_powm(qs[qi], (uint64_t)E[qi], r), r);
        uint64_t S3 = 0;
        for (size_t k = 3; k <= N; ++k) {
            uint64_t wk = A027530_mulm(L, A027530_inv(P[k] % r, r), r);
            uint64_t t = A027530_mulm(T[N * W + k] % r, T[k * W + 3] % r, r);
            S3 = (S3 + A027530_mulm(t, wk, r)) % r;
        }
        uint64_t Gm = 1;
        for (size_t qi = 0; qi < nq; ++qi)
            Gm = A027530_mulm(Gm, A027530_powm(qs[qi], (uint64_t)Gq[qi], r), r);
        uint64_t x = A027530_mulm(S3, A027530_inv(Gm, r), r);
        for (int j = 0; j < cnt; ++j) {
            x = (x + r - vs[j] % r) % r;
            x = A027530_mulm(x, A027530_inv(rs[j] % r, r), r);
        }
        rs[cnt] = r;
        vs[cnt] = x;
        cnt++;
    }
    unsigned __int128 acc = 0, mult = 1;
    for (int i = 0; i < cnt; ++i) {
        acc += (unsigned __int128)vs[i] * mult;
        mult *= (unsigned __int128)rs[i];
    }
    seq_t h = (seq_t)(uint64_t)(1ULL << 32);
    seq_t res = (seq_t)(uint64_t)(acc >> 64);
    res = res * h;
    res = res * h;
    res = res + (seq_t)(uint64_t)acc;

    free(P); free(T); free(Wk); free(qs); free(E); free(vN); free(Gq);
    return res;
}

seq_t a(idx_t n)
{
    if (n < 3) return 0;
    size_t N = (size_t)n;
    int w = A027530_width();
    if (w == 0) return A027530_exact(N);
    if (N > 120) return 0; /* far beyond any fixed-width range */
    return A027530_modular(N, w);
}
