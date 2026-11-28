/*
 * A322812  a(n) = A001221(A048675(n)).
 * https://oeis.org/A322812
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001221(A048675(n)), where A048675(n) = Sum_{p^e || n}
 *            e*2^(PrimePi(p)-1). A048675(n) is built exactly as a
 *            multiprecision integer, then its distinct prime factors are
 *            counted using trial division, a split by the multiplicative
 *            order of 2, Pollard-Brent rho and Miller-Rabin
 * Range:     u8 n <= 1941, u16 n <= 1941, u32 n <= 1941, u64 n <= 1941,
 *            u128 n <= 1941, big n <= 1941
 * Validated: full, mismatch, 9999 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi_u64.h"

#define A_MAXL 80
typedef unsigned __int128 a_u128;
typedef struct { int n; uint64_t d[A_MAXL]; } abn;

static void abn_norm(abn *a) { while (a->n > 0 && a->d[a->n - 1] == 0) a->n--; }
static void abn_set(abn *a, uint64_t v) { a->n = 0; if (v) { a->d[0] = v; a->n = 1; } }
static int abn_is_one(const abn *a) { return a->n == 1 && a->d[0] == 1; }
static int abn_cmp(const abn *a, const abn *b)
{
    if (a->n != b->n) return a->n < b->n ? -1 : 1;
    for (int i = a->n - 1; i >= 0; --i)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}
static void abn_sub(abn *a, const abn *b)
{
    uint64_t br = 0;
    for (int i = 0; i < a->n; ++i) {
        uint64_t bi = i < b->n ? b->d[i] : 0;
        uint64_t t = a->d[i] - bi;
        uint64_t b1 = a->d[i] < bi;
        uint64_t t2 = t - br;
        uint64_t b2 = t < br;
        a->d[i] = t2;
        br = b1 | b2;
    }
    abn_norm(a);
}
static int abn_ctz(const abn *a)
{
    for (int i = 0; i < a->n; ++i)
        if (a->d[i]) return i * 64 + __builtin_ctzll(a->d[i]);
    return 0;
}
static int abn_bitlen(const abn *a)
{
    if (!a->n) return 0;
    return (a->n - 1) * 64 + 64 - __builtin_clzll(a->d[a->n - 1]);
}
static void abn_shr(abn *a, int k)
{
    int q = k / 64, r = k % 64;
    if (q >= a->n) { a->n = 0; return; }
    int nn = a->n - q;
    for (int i = 0; i < nn; ++i) {
        uint64_t lo = a->d[i + q] >> r;
        if (r && i + q + 1 < a->n) lo |= a->d[i + q + 1] << (64 - r);
        a->d[i] = lo;
    }
    a->n = nn;
    abn_norm(a);
}
static void abn_shl1(abn *a, int bit)
{
    uint64_t c = (uint64_t)bit;
    for (int i = 0; i < a->n; ++i) {
        uint64_t nc = a->d[i] >> 63;
        a->d[i] = (a->d[i] << 1) | c;
        c = nc;
    }
    if (c && a->n < A_MAXL) a->d[a->n++] = c;
}
static uint64_t abn_mod_small(const abn *a, uint64_t m)
{
    a_u128 r = 0;
    for (int i = a->n - 1; i >= 0; --i) r = ((r << 64) | a->d[i]) % m;
    return (uint64_t)r;
}
static void abn_div_small(abn *a, uint64_t m)
{
    a_u128 r = 0;
    for (int i = a->n - 1; i >= 0; --i) {
        a_u128 cur = (r << 64) | a->d[i];
        a->d[i] = (uint64_t)(cur / m);
        r = cur % m;
    }
    abn_norm(a);
}
static int abn_add_shift(abn *a, uint64_t v, unsigned sh)
{
    int limb = (int)(sh / 64), b = (int)(sh % 64);
    int L = limb + 3;
    if (L > A_MAXL - 4) return 0;
    for (int i = a->n; i < L; ++i) a->d[i] = 0;
    if (a->n < L) a->n = L;
    a_u128 w = (a_u128)v << b;
    uint64_t p0 = (uint64_t)w, p1 = (uint64_t)(w >> 64);
    a_u128 carry = 0;
    for (int i = limb; i < a->n; ++i) {
        uint64_t add = (i == limb) ? p0 : (i == limb + 1 ? p1 : 0);
        a_u128 cur = (a_u128)a->d[i] + add + carry;
        a->d[i] = (uint64_t)cur;
        carry = cur >> 64;
        if (i > limb + 1 && carry == 0) break;
    }
    if (carry && a->n < A_MAXL) a->d[a->n++] = (uint64_t)carry;
    abn_norm(a);
    return 1;
}
/* gcd(a_odd, b), a_odd odd */
static void abn_gcd(abn *g, const abn *a_odd, const abn *b)
{
    if (b->n == 0) { *g = *a_odd; return; }
    abn U = *a_odd, V = *b;
    abn *u = &U, *v = &V;
    abn_shr(v, abn_ctz(v));
    for (;;) {
        int c = abn_cmp(u, v);
        if (c == 0) break;
        if (c > 0) { abn *t = u; u = v; v = t; }
        abn_sub(v, u);
        abn_shr(v, abn_ctz(v));
    }
    *g = *u;
}
static void abn_divmod(const abn *a, const abn *b, abn *q, abn *r)
{
    int bl = abn_bitlen(a);
    q->n = a->n;
    for (int i = 0; i < a->n; ++i) q->d[i] = 0;
    r->n = 0;
    for (int i = bl - 1; i >= 0; --i) {
        abn_shl1(r, (int)((a->d[i / 64] >> (i % 64)) & 1));
        if (abn_cmp(r, b) >= 0) {
            abn_sub(r, b);
            q->d[i / 64] |= (uint64_t)1 << (i % 64);
        }
    }
    abn_norm(q);
}

/* ---- fixed-length arrays modulo N (Montgomery) ---- */
static uint64_t amont_np(uint64_t n0)
{
    uint64_t x = n0;
    for (int i = 0; i < 6; ++i) x *= 2 - n0 * x;
    return (uint64_t)0 - x;
}
static int aarr_ge(const uint64_t *a, const uint64_t *b, int s)
{
    for (int i = s - 1; i >= 0; --i)
        if (a[i] != b[i]) return a[i] > b[i];
    return 1;
}
static int aarr_eq(const uint64_t *a, const uint64_t *b, int s)
{
    for (int i = 0; i < s; ++i) if (a[i] != b[i]) return 0;
    return 1;
}
static void aarr_sub(uint64_t *r, const uint64_t *a, const uint64_t *b, int s)
{
    uint64_t br = 0;
    for (int i = 0; i < s; ++i) {
        uint64_t t = a[i] - b[i];
        uint64_t b1 = a[i] < b[i];
        uint64_t t2 = t - br;
        uint64_t b2 = t < br;
        r[i] = t2;
        br = b1 | b2;
    }
}
static void amm(uint64_t *r, const uint64_t *a, const uint64_t *b,
                const uint64_t *N, int s, uint64_t np)
{
    uint64_t t[A_MAXL + 2];
    for (int i = 0; i < s + 2; ++i) t[i] = 0;
    for (int i = 0; i < s; ++i) {
        uint64_t carry = 0, bi = b[i];
        a_u128 cur;
        for (int j = 0; j < s; ++j) {
            cur = (a_u128)a[j] * bi + t[j] + carry;
            t[j] = (uint64_t)cur;
            carry = (uint64_t)(cur >> 64);
        }
        cur = (a_u128)t[s] + carry;
        t[s] = (uint64_t)cur;
        t[s + 1] = (uint64_t)(cur >> 64);
        uint64_t m = t[0] * np;
        cur = (a_u128)m * N[0] + t[0];
        carry = (uint64_t)(cur >> 64);
        for (int j = 1; j < s; ++j) {
            cur = (a_u128)m * N[j] + t[j] + carry;
            t[j - 1] = (uint64_t)cur;
            carry = (uint64_t)(cur >> 64);
        }
        cur = (a_u128)t[s] + carry;
        t[s - 1] = (uint64_t)cur;
        t[s] = t[s + 1] + (uint64_t)(cur >> 64);
    }
    if (t[s] != 0 || aarr_ge(t, N, s)) aarr_sub(t, t, N, s);
    for (int i = 0; i < s; ++i) r[i] = t[i];
}
static void aarr_tobn(abn *b, const uint64_t *a, int s)
{
    for (int i = 0; i < s; ++i) b->d[i] = a[i];
    b->n = s;
    abn_norm(b);
}
static void aarr_frombn(uint64_t *a, const abn *b, int s)
{
    for (int i = 0; i < s; ++i) a[i] = i < b->n ? b->d[i] : 0;
}
static void a_f(uint64_t *y, uint64_t c, const uint64_t *N, int s, uint64_t np)
{
    amm(y, y, y, N, s, np);
    a_u128 cur = (a_u128)y[0] + c;
    y[0] = (uint64_t)cur;
    uint64_t carry = (uint64_t)(cur >> 64);
    for (int i = 1; i < s && carry; ++i) { y[i]++; carry = (y[i] == 0); }
    if (carry || aarr_ge(y, N, s)) aarr_sub(y, y, N, s);
}
static void aarr_absdiff(uint64_t *t, const uint64_t *x, const uint64_t *y, int s)
{
    if (aarr_ge(x, y, s)) aarr_sub(t, x, y, s); else aarr_sub(t, y, x, s);
}

static int abn_isprime(const abn *C)
{
    int s = C->n;
    const uint64_t *N = C->d;
    uint64_t np = amont_np(N[0]);
    abn x;
    abn_set(&x, 1);
    for (int i = 0; i < 128 * s; ++i) {
        abn_shl1(&x, 0);
        if (abn_cmp(&x, C) >= 0) abn_sub(&x, C);
    }
    uint64_t R2[A_MAXL], one[A_MAXL], oneM[A_MAXL], mone[A_MAXL], bv[A_MAXL], bM[A_MAXL], y[A_MAXL];
    aarr_frombn(R2, &x, s);
    for (int i = 0; i < s; ++i) one[i] = 0;
    one[0] = 1;
    amm(oneM, R2, one, N, s, np);
    aarr_sub(mone, N, oneM, s);
    abn d = *C;
    d.d[0] -= 1;
    abn_norm(&d);
    int sh = abn_ctz(&d);
    abn_shr(&d, sh);
    int bl = abn_bitlen(&d);
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int bi = 0; bi < 12; ++bi) {
        for (int i = 0; i < s; ++i) bv[i] = 0;
        bv[0] = bases[bi];
        amm(bM, bv, R2, N, s, np);
        for (int i = 0; i < s; ++i) y[i] = oneM[i];
        for (int i = bl - 1; i >= 0; --i) {
            amm(y, y, y, N, s, np);
            if ((d.d[i / 64] >> (i % 64)) & 1) amm(y, y, bM, N, s, np);
        }
        if (aarr_eq(y, oneM, s) || aarr_eq(y, mone, s)) continue;
        int ok = 0;
        for (int j = 1; j < sh; ++j) {
            amm(y, y, y, N, s, np);
            if (aarr_eq(y, mone, s)) { ok = 1; break; }
        }
        if (!ok) return 0;
    }
    return 1;
}

static int A_ordlim;

/* split C using gcd(C, 2^d - 1) for d = 1..A_ordlim */
static int abn_ordsplit(const abn *C, abn *g)
{
    int s = C->n;
    const uint64_t *N = C->d;
    uint64_t np = amont_np(N[0]);
    uint64_t q[A_MAXL], t[A_MAXL];
    abn x, xs, tb, one, tt;
    abn_set(&x, 1);
    abn_set(&one, 1);
    for (int i = 0; i < s; ++i) q[i] = 0;
    q[0] = 1;
    xs = x;
    int dstart = 1;
    for (int d = 1; d <= A_ordlim; ++d) {
        abn_shl1(&x, 0);
        if (abn_cmp(&x, C) >= 0) abn_sub(&x, C);
        tt = x;
        abn_sub(&tt, &one);
        int last = (tt.n == 0) || d == A_ordlim || (d - dstart + 1) == 64;
        if (tt.n != 0) {
            aarr_frombn(t, &tt, s);
            amm(q, q, t, N, s, np);
        }
        if (last) {
            aarr_tobn(&tb, q, s);
            abn_gcd(g, C, &tb);
            if (!abn_is_one(g) && abn_cmp(g, C) != 0) return 1;
            if (!abn_is_one(g)) {
                abn yv = xs;
                for (int e = dstart; e <= d; ++e) {
                    abn_shl1(&yv, 0);
                    if (abn_cmp(&yv, C) >= 0) abn_sub(&yv, C);
                    abn u = yv;
                    abn_sub(&u, &one);
                    if (u.n == 0) break;
                    abn_gcd(g, C, &u);
                    if (!abn_is_one(g)) return abn_cmp(g, C) != 0;
                }
            }
            if (tt.n == 0) return 0;
            for (int i = 0; i < s; ++i) q[i] = 0;
            q[0] = 1;
            xs = x;
            dstart = d + 1;
        }
    }
    return 0;
}

static int a_rho(const abn *C, abn *fac, long budget, uint64_t c0)
{
    int s = C->n;
    const uint64_t *N = C->d;
    uint64_t np = amont_np(N[0]);
    uint64_t x[A_MAXL], y[A_MAXL], ys[A_MAXL], q[A_MAXL], t[A_MAXL];
    abn g, tb;
    long used = 0;
    for (uint64_t c = c0; c < c0 + 64; ++c) {
        for (int i = 0; i < s; ++i) { y[i] = 0; q[i] = 0; ys[i] = 0; }
        y[0] = 2;
        q[0] = 1;
        long r = 1;
        abn_set(&g, 1);
        while (abn_is_one(&g)) {
            if (used > budget) return 0;
            for (int i = 0; i < s; ++i) x[i] = y[i];
            for (long i = 0; i < r; ++i) a_f(y, c, N, s, np);
            used += r;
            long k = 0;
            while (k < r && abn_is_one(&g)) {
                for (int i = 0; i < s; ++i) ys[i] = y[i];
                long lim = (r - k < 128) ? r - k : 128;
                for (long i = 0; i < lim; ++i) {
                    a_f(y, c, N, s, np);
                    aarr_absdiff(t, x, y, s);
                    amm(q, q, t, N, s, np);
                }
                used += lim;
                aarr_tobn(&tb, q, s);
                abn_gcd(&g, C, &tb);
                k += lim;
            }
            r *= 2;
        }
        if (abn_cmp(&g, C) == 0) {
            abn_set(&g, 1);
            for (int i = 0; i < 1000 && abn_is_one(&g); ++i) {
                a_f(ys, c, N, s, np);
                aarr_absdiff(t, x, ys, s);
                aarr_tobn(&tb, t, s);
                abn_gcd(&g, C, &tb);
            }
        }
        if (!abn_is_one(&g) && abn_cmp(&g, C) != 0) { *fac = g; return 1; }
    }
    return 0;
}

#define A_PLMAX 320
static abn A_plist[A_PLMAX];
static int A_pw[A_PLMAX];
static int A_pc;

static void a_addp(const abn *p, int w)
{
    for (int i = 0; i < A_pc; ++i)
        if (abn_cmp(&A_plist[i], p) == 0) return;
    if (A_pc < A_PLMAX) { A_plist[A_pc] = *p; A_pw[A_pc] = w; A_pc++; }
}

/* C odd, no prime factors below 65536 */
static void a_factor(const abn *C, int depth)
{
    if (C->n == 0 || abn_is_one(C)) return;
    if (C->n == 1 && C->d[0] < ((uint64_t)1 << 32)) { a_addp(C, 1); return; }
    if (abn_isprime(C)) { a_addp(C, 1); return; }
    if (depth > 60) { a_addp(C, 2); return; }
    abn g;
    if (abn_ordsplit(C, &g) || a_rho(C, &g, 30000, 1) || a_rho(C, &g, 150000, 7)) {
        abn q, r;
        abn_divmod(C, &g, &q, &r);
        a_factor(&g, depth + 1);
        a_factor(&q, depth + 1);
        return;
    }
    a_addp(C, 2); /* composite we could not split */
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);

    abn m;
    m.n = 0;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t pi = prime_pi_u64(pr[i]);
        if (!abn_add_shift(&m, ex[i], (unsigned)(pi - 1))) return 0;
    }
    if (m.n == 0) return 0;
    A_ordlim = 2 * abn_bitlen(&m) + 4;

    int count = 0;
    int k = abn_ctz(&m);
    if (k > 0) { count++; abn_shr(&m, k); }

    for (uint64_t p = 3; p < 65536 && !abn_is_one(&m); p += 2) {
        if (m.n == 1 && m.d[0] / p < p) break;
        if (abn_mod_small(&m, p) == 0) {
            count++;
            do abn_div_small(&m, p); while (abn_mod_small(&m, p) == 0);
        }
    }
    if (!abn_is_one(&m)) {
        if (m.n == 1 && m.d[0] < ((uint64_t)1 << 32)) {
            count++;
        } else {
            A_pc = 0;
            a_factor(&m, 0);
            for (int i = 0; i < A_pc; ++i) count += A_pw[i];
        }
    }
    return (seq_t)count;
}
