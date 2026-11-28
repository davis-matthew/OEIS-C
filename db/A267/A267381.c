/*
 * A267381  Positions of first occurrence of 2,3,4, ... in A267380.
 * https://oeis.org/A267381
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(2) = 2, a(3) = 1 (direct search of A094186); for n >= 4, a(n)
 *            = n - 2 + Sum_{L=1..n-3} S(2 + T(k_L)), where T(x) = x*(x+1)/2,
 *            k_1 = 1, k_{L+1} = 3 + T(k_L) (k_L is where the first run of L
 *            zeros in A094186 ends), and S(K) = Sum_{q<=K}
 *            A094186(q)*(K+1-q). Large S(K) values come from the block se...
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 7, u64 n <= 8, u128 n <= 9,
 *            big any n
 * Validated: full, pass, 11 terms through n = 12 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A267381_WMAX 5000

static unsigned char A267381_W[A267381_WMAX + 2]; /* 1-based A094186 */
static int A267381_winit = 0;

static void A267381_build_word(void)
{
    size_t len = 2, k = 1, i;
    if (A267381_winit) return;
    A267381_W[1] = 0; A267381_W[2] = 1;
    while (len < A267381_WMAX) {
        for (i = 1; i <= k && len < A267381_WMAX; ++i) {
            A267381_W[len + 1] = A267381_W[i];
            ++len;
        }
        ++k;
    }
    A267381_winit = 1;
}

static uint64_t A267381_mulm(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((unsigned __int128)a * b % m);
}

static uint64_t A267381_powm(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A267381_mulm(r, b, m);
        b = A267381_mulm(b, b, m);
        e >>= 1;
    }
    return r;
}

static int A267381_isprime(uint64_t n)
{
    static const uint64_t bases[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    uint64_t d;
    int s = 0, i, r;
    if (n < 2) return 0;
    for (i = 0; i < 12; ++i) {
        if (n == bases[i]) return 1;
        if (n % bases[i] == 0) return 0;
    }
    d = n - 1;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (i = 0; i < 12; ++i) {
        uint64_t x = A267381_powm(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        for (r = 1; r < s; ++r) {
            x = A267381_mulm(x, x, n);
            if (x == n - 1) break;
        }
        if (r == s) return 0;
    }
    return 1;
}

/* ---- arithmetic modulo the current prime ---- */
static uint64_t A267381_MP;
static uint64_t A267381_inv2;
static uint64_t *A267381_ifa = NULL;
static uint64_t *A267381_pre = NULL, *A267381_suf = NULL;

static uint64_t A267381_mm(uint64_t a, uint64_t b) { return A267381_mulm(a, b, A267381_MP); }
static uint64_t A267381_ma(uint64_t a, uint64_t b) { uint64_t s = a + b; return s >= A267381_MP ? s - A267381_MP : s; }
static uint64_t A267381_ms(uint64_t a, uint64_t b) { return a >= b ? a - b : a + A267381_MP - b; }

static uint64_t A267381_Tm(uint64_t x)
{
    return A267381_mm(A267381_mm(x, A267381_ma(x, 1)), A267381_inv2);
}

/* y[i] = value at node i+1, i = 0..D; evaluate at x (mod MP) */
static uint64_t A267381_lag(const uint64_t *y, int D, uint64_t x)
{
    int i;
    uint64_t res = 0;
    A267381_pre[0] = 1;
    for (i = 0; i <= D; ++i)
        A267381_pre[i + 1] = A267381_mm(A267381_pre[i], A267381_ms(x, (uint64_t)(i + 1)));
    A267381_suf[D + 1] = 1;
    for (i = D; i >= 0; --i)
        A267381_suf[i] = A267381_mm(A267381_suf[i + 1], A267381_ms(x, (uint64_t)(i + 1)));
    for (i = 0; i <= D; ++i) {
        uint64_t t = A267381_mm(y[i], A267381_mm(A267381_pre[i], A267381_suf[i + 1]));
        t = A267381_mm(t, A267381_mm(A267381_ifa[i], A267381_ifa[D - i]));
        if ((D - i) & 1) res = A267381_ms(res, t);
        else res = A267381_ma(res, t);
    }
    return res;
}

/* g(q) = Sum_{i=q..j} f(2 + T(i-1) + q); deg g = 2d+1; returns values at 1..D+1 */
static uint64_t *A267381_step(const uint64_t *f, int d, uint64_t jm)
{
    int D = 2 * d + 1, q, t;
    uint64_t *g = (uint64_t *)malloc((size_t)(D + 1) * sizeof(uint64_t));
    uint64_t *Pv = (uint64_t *)malloc((size_t)(D + 1) * sizeof(uint64_t));
    for (q = 1; q <= D + 1; ++q) {
        uint64_t acc = 0, pqm1 = 0;
        for (t = 1; t <= D + 1; ++t) {
            uint64_t c = 2 + (uint64_t)(t - 1) * (uint64_t)t / 2 + (uint64_t)q;
            acc = A267381_ma(acc, A267381_lag(f, d, c % A267381_MP));
            Pv[t - 1] = acc;
            if (t == q - 1) pqm1 = acc;
        }
        g[q - 1] = A267381_ms(A267381_lag(Pv, D, jm), pqm1);
    }
    free(Pv);
    return g;
}

static uint64_t A267381_kex[6];
static uint64_t *A267381_kmod = NULL;

/* Sum_{q <= k_L} W[q] f(q) */
static uint64_t A267381_phik(int L, const uint64_t *f, int d)
{
    if (L <= 5) {
        uint64_t m = A267381_kex[L], q, s = 0;
        for (q = 1; q <= m; ++q)
            if (A267381_W[q]) s = A267381_ma(s, A267381_lag(f, d, q % A267381_MP));
        return s;
    } else {
        uint64_t *g = A267381_step(f, d, A267381_kmod[L - 1]);
        uint64_t r = A267381_ma(A267381_lag(f, d, 2), A267381_phik(L - 1, g, 2 * d + 1));
        free(g);
        return r;
    }
}

static uint64_t A267381_SL(int L)
{
    if (L <= 4) {
        uint64_t k = A267381_kex[L];
        uint64_t K = 2 + k * (k + 1) / 2, q, s = 0;
        for (q = 1; q <= K; ++q)
            if (A267381_W[q]) s += (K + 1 - q);
        return s % A267381_MP;
    } else {
        uint64_t f[2], r, *g;
        uint64_t Km = A267381_ma(2 % A267381_MP, A267381_Tm(A267381_kmod[L]));
        f[0] = Km;
        f[1] = A267381_ms(Km, 1);
        g = A267381_step(f, 1, A267381_kmod[L]);
        r = A267381_ma(f[1], A267381_phik(L, g, 3));
        free(g);
        return r;
    }
}

static uint64_t *A267381_primes = NULL;
static size_t A267381_np = 0;

static void A267381_get_primes(size_t cnt)
{
    uint64_t c;
    if (A267381_np >= cnt) return;
    A267381_primes = (uint64_t *)realloc(A267381_primes, cnt * sizeof(uint64_t));
    c = A267381_np ? A267381_primes[A267381_np - 1] - 2 : ((uint64_t)1 << 62) - 1;
    while (A267381_np < cnt) {
        if (A267381_isprime(c)) A267381_primes[A267381_np++] = c;
        c -= 2;
    }
}

seq_t a(idx_t n)
{
    int v = (int)n, Lmax, Dmax, nmax, L, i, j;
    size_t np, pi;
    uint64_t *res, *dg;
    seq_t out, mult;

    A267381_build_word();

    if (v <= 6) {
        uint64_t prev = 0, idx = 0, q;
        for (q = 1; q <= A267381_WMAX; ++q) {
            if (A267381_W[q]) {
                if (prev && q - prev == (uint64_t)v) return (seq_t)idx;
                prev = q;
                ++idx;
            }
        }
        return (seq_t)0;
    }

    /* exact small k_L */
    A267381_kex[1] = 1;
    for (L = 1; L < 5; ++L)
        A267381_kex[L + 1] = 3 + A267381_kex[L] * (A267381_kex[L] + 1) / 2;

    Lmax = v - 3;
    Dmax = (Lmax >= 5) ? ((1 << (Lmax - 3)) - 1) : 1;
    nmax = Dmax + 2;

    {
        int bits = 13 << (v - 6);
        np = (size_t)(bits / 61 + 2);
    }
    A267381_get_primes(np);

    A267381_ifa = (uint64_t *)malloc((size_t)(nmax + 2) * sizeof(uint64_t));
    A267381_pre = (uint64_t *)malloc((size_t)(nmax + 3) * sizeof(uint64_t));
    A267381_suf = (uint64_t *)malloc((size_t)(nmax + 3) * sizeof(uint64_t));
    A267381_kmod = (uint64_t *)malloc((size_t)(Lmax + 2) * sizeof(uint64_t));
    res = (uint64_t *)malloc(np * sizeof(uint64_t));

    for (pi = 0; pi < np; ++pi) {
        uint64_t P = A267381_primes[pi], fct, tot;
        A267381_MP = P;
        A267381_inv2 = (P + 1) / 2;
        fct = 1;
        for (i = 1; i <= nmax; ++i) fct = A267381_mm(fct, (uint64_t)i);
        A267381_ifa[nmax] = A267381_powm(fct, P - 2, P);
        for (i = nmax; i >= 1; --i) A267381_ifa[i - 1] = A267381_mm(A267381_ifa[i], (uint64_t)i);

        A267381_kmod[1] = 1;
        for (L = 1; L < Lmax + 1; ++L)
            A267381_kmod[L + 1] = A267381_ma(3 % P, A267381_Tm(A267381_kmod[L]));

        tot = (uint64_t)(v - 2) % P;
        for (L = 1; L <= Lmax; ++L) tot = A267381_ma(tot, A267381_SL(L));
        res[pi] = tot;
    }

    /* Garner CRT */
    dg = (uint64_t *)malloc(np * sizeof(uint64_t));
    for (i = 0; i < (int)np; ++i) {
        uint64_t pi_ = A267381_primes[i], x = res[i];
        for (j = 0; j < i; ++j) {
            uint64_t dj = dg[j] % pi_;
            uint64_t inv = A267381_powm(A267381_primes[j] % pi_, pi_ - 2, pi_);
            x = A267381_mulm((x + pi_ - dj) % pi_, inv, pi_);
        }
        dg[i] = x;
    }
    out = 0;
    mult = 1;
    for (i = 0; i < (int)np; ++i) {
        out += (seq_t)dg[i] * mult;
        mult *= (seq_t)A267381_primes[i];
    }

    free(dg);
    free(res);
    free(A267381_kmod); A267381_kmod = NULL;
    free(A267381_ifa); A267381_ifa = NULL;
    free(A267381_pre); A267381_pre = NULL;
    free(A267381_suf); A267381_suf = NULL;
    return out;
}
