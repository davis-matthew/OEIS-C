/*
 * A284909  a(n) = A000041(A000009(n)).
 * https://oeis.org/A284909
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000041(A000009(n)). A000009(n) comes from the
 *            distinct-parts DP (coefficient of x^n in Product_{m>=1}
 *            (1+x^m)). A000041(N) uses Euler's pentagonal recurrence p(N) =
 *            Sum_{k>=1} (-1)^(k+1) (p(N-k(3k-1)/2) + p(N-k(3k+1)/2)), p(0) =
 *            1, for small N. For large N it uses the Hardy-Ramanujan-Rade...
 * Range:     u8 n <= 12, u16 n <= 17, u32 n <= 24, u64 n <= 32, u128 n <= 42,
 *            big any n
 * Validated: full, pass, 101 terms through n = 100 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

/* ---------- Euler pentagonal recurrence (small N) ---------- */
static seq_t *A284909_p = NULL;
static size_t A284909_cap = 0;
static size_t A284909_len = 0;

static seq_t A284909_euler(size_t n)
{
    size_t need = n + 1;
    if (need > A284909_cap) {
        size_t cap = A284909_cap ? A284909_cap : 1024;
        size_t i;
        seq_t *m;
        while (cap < need) cap *= 2;
        m = mem_new(seq_t, cap);
        for (i = 0; i < A284909_len; i++) m[i] = A284909_p[i];
        if (A284909_p) mem_free(A284909_p);
        A284909_p = m;
        A284909_cap = cap;
    }
    while (A284909_len < need) {
        size_t m = A284909_len;
        seq_t pos = 0, neg = 0;
        if (m == 0) {
            pos = 1;
        } else {
            size_t k;
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > m) break;
                if (k & 1) {
                    pos += A284909_p[m - g1];
                    if (g2 <= m) pos += A284909_p[m - g2];
                } else {
                    neg += A284909_p[m - g1];
                    if (g2 <= m) neg += A284909_p[m - g2];
                }
            }
        }
        A284909_p[m] = pos - neg;
        A284909_len++;
    }
    return A284909_p[n];
}

/* ---------- A000009(n) as a native integer ---------- */
static uint64_t A284909_q(idx_t n)
{
    uint64_t *d = (uint64_t *)malloc(((size_t)n + 1) * sizeof(uint64_t));
    uint64_t r;
    size_t m, j;
    for (j = 0; j <= (size_t)n; j++) d[j] = 0;
    d[0] = 1;
    for (m = 1; m <= (size_t)n; m++)
        for (j = (size_t)n; j >= m; j--)
            d[j] += d[j - m];
    r = d[n];
    free(d);
    return r;
}

static int A284909_isbig(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 200; i++) t = t + t;
    return (t != 0) ? 1 : 0;
}

static uint64_t A284909_isqrt64(uint64_t v)
{
    uint64_t x = 0, b = (uint64_t)1 << 62;
    while (b > v) b >>= 2;
    while (b != 0) {
        if (v >= x + b) { v -= x + b; x = (x >> 1) + b; }
        else x >>= 1;
        b >>= 2;
    }
    return x;
}

static int A284909_bitlen64(uint64_t v)
{
    int b = 0;
    while (v) { v >>= 1; b++; }
    return b;
}

/* SHARED_HELPER: integer square root of an arbitrary-precision value (Newton) */
static seq_t A284909_isqrt(seq_t v)
{
    seq_t x, y, t;
    int b = 0;
    if (v == 0) return 0;
    t = v;
    while (t > 0) { t >>= 1; b++; }
    x = (seq_t)1 << ((b + 1) / 2 + 1);
    for (;;) {
        y = (x + v / x) >> 1;
        if (y >= x) return x;
        x = y;
    }
}

/* atan(1/x) * 2^prec */
static seq_t A284909_atan_inv(uint64_t x, int prec)
{
    seq_t pw = ((seq_t)1 << prec) / (seq_t)x;
    seq_t x2 = (seq_t)x * (seq_t)x;
    seq_t pos = 0, neg = 0;
    uint64_t i;
    for (i = 0;; i++) {
        seq_t t = pw / (seq_t)(2 * i + 1);
        if (t == 0) break;
        if (i & 1) neg += t; else pos += t;
        pw /= x2;
    }
    return pos - neg;
}

/* atanh(1/x) * 2^prec */
static seq_t A284909_atanh_inv(uint64_t x, int prec)
{
    seq_t pw = ((seq_t)1 << prec) / (seq_t)x;
    seq_t x2 = (seq_t)x * (seq_t)x;
    seq_t s = 0;
    uint64_t i;
    for (i = 0;; i++) {
        seq_t t = pw / (seq_t)(2 * i + 1);
        if (t == 0) break;
        s += t;
        pw /= x2;
    }
    return s;
}

/* exp(r) at scale 2^P, for 0 <= r < 1 (r at scale 2^P) */
static seq_t A284909_exp_small(seq_t r, int P)
{
    seq_t one = (seq_t)1 << P;
    seq_t s = one, t = one;
    uint64_t i;
    for (i = 1;; i++) {
        t = ((t * r) >> P) / (seq_t)i;
        if (t == 0) break;
        s += t;
    }
    return s;
}

/* cos(x) at scale 2^P, for 0 <= x <= Pi/2 (x at scale 2^P) */
static seq_t A284909_cos(seq_t x, int P)
{
    seq_t x2 = (x * x) >> P;
    seq_t t = (seq_t)1 << P;
    seq_t pos = t, neg = 0;
    uint64_t i;
    for (i = 1;; i++) {
        t = ((t * x2) >> P) / (seq_t)((2 * i - 1) * (2 * i));
        if (t == 0) break;
        if (i & 1) neg += t; else pos += t;
    }
    if (neg >= pos) return 0;
    return pos - neg;
}

static seq_t A284909_rademacher(uint64_t N)
{
    const int G0 = 64;
    uint64_t D = 24 * N - 1;
    uint64_t sD = A284909_isqrt64(D);
    uint64_t zest = ((sD + 1) * 524) / 1000 + 1;   /* >= Pi*sqrt(D)/6 */
    int zb1 = (int)(zest * 3 / 2 + 2);
    int PC = zb1 + 160;
    uint64_t K = A284909_isqrt64(N) + 2;
    uint64_t k;
    seq_t PI, LN2, SQ, Z, POS = 0, NEG = 0;

    PI = (A284909_atan_inv(5, PC + 32) * 16 - A284909_atan_inv(239, PC + 32) * 4) >> 32;
    LN2 = (A284909_atanh_inv(3, PC + 32) * 2) >> 32;
    SQ = A284909_isqrt((seq_t)D << (2 * PC));
    Z = ((PI * SQ) / 6) >> PC;

    for (k = 1; k <= K; k++) {
        int P = (int)((zest * 3) / (2 * k)) + 2 + 80 + 2 * A284909_bitlen64(k);
        int sh, m;
        uint64_t Nmod = N % k, l;
        seq_t piP, ln2P, Spos = 0, Sneg = 0, S, z, r, E, Einv, ch, snh, soz, H, T;
        int sneg;
        if (P > PC) P = PC;
        sh = PC - P;
        piP = PI >> sh;
        ln2P = LN2 >> sh;
        for (l = 0; l < 2 * k; l++) {
            if ((((3 * l * l + l) / 2) % k + Nmod) % k == 0) {
                uint64_t j = (6 * l + 1) % (12 * k);
                int neg = (int)(l & 1);
                seq_t x, c;
                if (j > 6 * k) j = 12 * k - j;
                if (j > 3 * k) { j = 6 * k - j; neg ^= 1; }
                x = piP * (seq_t)j / (seq_t)(6 * k);
                c = A284909_cos(x, P);
                if (neg) Sneg += c; else Spos += c;
            }
        }
        if (Spos == Sneg) continue;
        sneg = (Spos < Sneg) ? 1 : 0;
        S = sneg ? (Sneg - Spos) : (Spos - Sneg);
        z = (Z >> sh) / (seq_t)k;
        m = (int)(long long)(z / ln2P);
        r = z - ln2P * (seq_t)m;
        E = A284909_exp_small(r, P) << m;
        Einv = ((seq_t)1 << (2 * P)) / E;
        ch = (E + Einv) >> 1;
        snh = (E - Einv) >> 1;
        soz = (snh << P) / z;
        if (ch <= soz) continue;
        H = ch - soz;
        T = ((S * H * 4) / (seq_t)D) >> (2 * P - G0);
        if (sneg) NEG += T; else POS += T;
    }
    return (POS - NEG + ((seq_t)1 << (G0 - 1))) >> G0;
}

seq_t a(idx_t n)
{
    uint64_t N = A284909_q(n);
    if (N <= 3000 || !A284909_isbig()) {
        if (N > 4000000) return 0; /* value cannot fit a native seq_t */
        return A284909_euler((size_t)N);
    }
    return A284909_rademacher(N);
}
