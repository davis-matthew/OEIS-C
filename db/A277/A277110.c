/*
 * A277110  a(n) = A066048(a(n-1) + a(n-2)) with a(0) = 0 and a(1) = 1.
 * https://oeis.org/A277110
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A066048(a(n-1) + a(n-2)), a(0) = 0, a(1) = 1, where
 *            A066048(m) = Pmin(m)*Pmax(m). Uses a(n) = a(n+480) for n > 1440.
 *            Every value is below 2^127, so all work is done in unsigned
 *            __int128 and the sum is factored with trial division and
 *            Pollard-Brent rho
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 28, u64 n <= 322,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef unsigned __int128 A277110_u128;

typedef struct {
    A277110_u128 N, ninv, one, r2;
} A277110_mont;

static void A277110_mulfull(A277110_u128 a, A277110_u128 b,
                            A277110_u128 *hi, A277110_u128 *lo)
{
    const A277110_u128 M64 = (A277110_u128)0xFFFFFFFFFFFFFFFFULL;
    A277110_u128 a0 = a & M64, a1 = a >> 64, b0 = b & M64, b1 = b >> 64;
    A277110_u128 p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
    A277110_u128 mid = (p00 >> 64) + (p01 & M64) + (p10 & M64);
    *lo = (p00 & M64) | (mid << 64);
    *hi = p11 + (p01 >> 64) + (p10 >> 64) + (mid >> 64);
}

static A277110_u128 A277110_redc(const A277110_mont *M, A277110_u128 th, A277110_u128 tl)
{
    A277110_u128 m = tl * M->ninv, mh, ml;
    A277110_mulfull(m, M->N, &mh, &ml);
    A277110_u128 t = th + mh + (A277110_u128)(tl != 0);
    if (t >= M->N) t -= M->N;
    return t;
}

static A277110_u128 A277110_mmul(const A277110_mont *M, A277110_u128 a, A277110_u128 b)
{
    A277110_u128 h, l;
    A277110_mulfull(a, b, &h, &l);
    return A277110_redc(M, h, l);
}

/* N odd, 1 < N < 2^127 */
static void A277110_setup(A277110_mont *M, A277110_u128 N)
{
    A277110_u128 inv = N;
    int i;
    M->N = N;
    for (i = 0; i < 7; i++) inv *= (A277110_u128)2 - N * inv;
    M->ninv = (A277110_u128)0 - inv;
    M->one = ((A277110_u128)0 - N) % N;
    {
        A277110_u128 x = M->one;
        for (i = 0; i < 128; i++) {
            x += x;
            if (x >= N) x -= N;
        }
        M->r2 = x;
    }
}

static A277110_u128 A277110_tomont(const A277110_mont *M, A277110_u128 x)
{
    return A277110_mmul(M, x % M->N, M->r2);
}

static A277110_u128 A277110_mpow(const A277110_mont *M, A277110_u128 b, A277110_u128 e)
{
    A277110_u128 r = M->one;
    while (e) {
        if (e & 1) r = A277110_mmul(M, r, b);
        b = A277110_mmul(M, b, b);
        e >>= 1;
    }
    return r;
}

static A277110_u128 A277110_gcd(A277110_u128 a, A277110_u128 b)
{
    while (b) {
        A277110_u128 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static A277110_u128 A277110_isqrt(A277110_u128 x)
{
    A277110_u128 r = 0, bit = (A277110_u128)1 << 126;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= r + bit) {
            x -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return r;
}

static bool A277110_isprime(A277110_u128 n)
{
    static const unsigned sp[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    int i, s = 0, r;
    if (n < 2) return false;
    for (i = 0; i < 16; i++)
        if (n % sp[i] == 0) return n == (A277110_u128)sp[i];
    A277110_mont M;
    A277110_setup(&M, n);
    A277110_u128 d = n - 1;
    while (!(d & 1)) { d >>= 1; s++; }
    A277110_u128 mone = M.N - M.one;
    for (i = 0; i < 16; i++) {
        A277110_u128 x = A277110_mpow(&M, A277110_tomont(&M, sp[i]), d);
        if (x == M.one || x == mone) continue;
        bool ok = false;
        for (r = 1; r < s; r++) {
            x = A277110_mmul(&M, x, x);
            if (x == mone) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

/* n odd composite; returns a nontrivial factor */
static A277110_u128 A277110_rho(A277110_u128 n)
{
    A277110_mont M;
    A277110_setup(&M, n);
    A277110_u128 c;
    for (c = 1;; c++) {
        A277110_u128 cm = A277110_tomont(&M, c);
        A277110_u128 y = A277110_tomont(&M, c + 1), x = y, ys = y, q = M.one, g = 1;
        unsigned long long r = 1, k, i;
        const unsigned long long mstep = 128;
        do {
            x = y;
            for (i = 0; i < r; i++) {
                y = A277110_mmul(&M, y, y) + cm;
                if (y >= n) y -= n;
            }
            k = 0;
            do {
                unsigned long long lim = (r - k < mstep) ? (r - k) : mstep;
                ys = y;
                for (i = 0; i < lim; i++) {
                    y = A277110_mmul(&M, y, y) + cm;
                    if (y >= n) y -= n;
                    q = A277110_mmul(&M, q, x > y ? x - y : y - x);
                }
                g = A277110_gcd(q, n);
                k += mstep;
            } while (k < r && g == 1);
            r <<= 1;
        } while (g == 1);
        if (g == n) {
            do {
                ys = A277110_mmul(&M, ys, ys) + cm;
                if (ys >= n) ys -= n;
                g = A277110_gcd(x > ys ? x - ys : ys - x, n);
            } while (g == 1);
        }
        if (g != n) return g;
    }
}

static void A277110_upd(A277110_u128 p, A277110_u128 *mn, A277110_u128 *mx, bool *have)
{
    if (!*have) { *mn = p; *mx = p; *have = true; return; }
    if (p < *mn) *mn = p;
    if (p > *mx) *mx = p;
}

static void A277110_split(A277110_u128 m, A277110_u128 *mn, A277110_u128 *mx, bool *have)
{
    if (m == 1) return;
    if (A277110_isprime(m)) { A277110_upd(m, mn, mx, have); return; }
    {
        A277110_u128 s = A277110_isqrt(m);
        if (s * s == m) { A277110_split(s, mn, mx, have); return; }
    }
    A277110_u128 d = A277110_rho(m);
    A277110_split(d, mn, mx, have);
    A277110_split(m / d, mn, mx, have);
}

static A277110_u128 A277110_f(A277110_u128 m)
{
    if (m < 2) return m;
    A277110_u128 mn = 0, mx = 0;
    bool have = false;
    unsigned p;
    if ((m & 1) == 0) {
        A277110_upd(2, &mn, &mx, &have);
        while ((m & 1) == 0) m >>= 1;
    }
    for (p = 3; p < 20000 && (A277110_u128)p * p <= m; p += 2) {
        if (m % p == 0) {
            A277110_upd(p, &mn, &mx, &have);
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) A277110_split(m, &mn, &mx, &have);
    return mn * mx;
}

static seq_t A277110_toseq(A277110_u128 x)
{
    uint64_t hi = (uint64_t)(x >> 64), lo = (uint64_t)x;
    seq_t r = (seq_t)hi;
    if (hi) {
        int i;
        for (i = 0; i < 4; i++) r = (seq_t)(r * (seq_t)65536);
    }
    r = (seq_t)(r + (seq_t)lo);
    return r;
}

#define A277110_MAXN 1921
static A277110_u128 A277110_cache[A277110_MAXN];
static size_t A277110_cnt = 0;

seq_t a(idx_t n)
{
    if (n > 1920) n = 1441 + (n - 1441) % 480;
    if (A277110_cnt == 0) {
        A277110_cache[0] = 0;
        A277110_cache[1] = 1;
        A277110_cnt = 2;
    }
    while (A277110_cnt <= (size_t)n) {
        A277110_cache[A277110_cnt] =
            A277110_f(A277110_cache[A277110_cnt - 1] + A277110_cache[A277110_cnt - 2]);
        A277110_cnt++;
    }
    return A277110_toseq(A277110_cache[n]);
}
