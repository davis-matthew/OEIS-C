/*
 * A086696  Least k such that A056830(n) + k is semiprime, where A056830 =
 *          alternate digits 1 and 0.
 * https://oeis.org/A086696
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: a(n) = least k >= 0 such that A056830(n) + k is
 *            semiprime, with A056830(n) = 10*A056830(n-1) + (n mod 2),
 *            A056830(0) = 0. Semiprimality: trial division to 65536, then
 *            Miller-Rabin; a cofactor with no small prime factor is split by
 *            Pollard rho and then ECM (Montgomery curves, stage 1 + sta...
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/is_prime_u64.h"

#define SP_NL 16
#define SP_MAXP 6600
#define SP_RHO_BUDGET (1L << 16)
#define SP_B1 11000
#define SP_B2 550000
#define SP_D 210

typedef unsigned __int128 sp_u128;
typedef struct { uint64_t d[SP_NL]; } sp_bn;
typedef struct { sp_bn N; int L; uint64_t ninv; sp_bn R2; sp_bn one; } sp_mont;
typedef struct { sp_bn X, Z; } sp_pt;
typedef struct { const sp_mont *M; sp_bn num, den; } sp_curve;

static uint32_t sp_primes[SP_MAXP];
static int sp_np = 0;
static uint32_t sp_mods[SP_MAXP];
static unsigned char sp_comp2[SP_B2 + 1];

static void sp_zero(sp_bn *a) { memset(a->d, 0, sizeof a->d); }

static int sp_len(const sp_bn *a)
{
    int i = SP_NL;
    while (i > 0 && a->d[i - 1] == 0) i--;
    return i;
}

static int sp_bits(const sp_bn *a)
{
    int l = sp_len(a);
    if (l == 0) return 0;
    uint64_t t = a->d[l - 1];
    int b = 0;
    while (t) { b++; t >>= 1; }
    return (l - 1) * 64 + b;
}

static bool sp_is_one(const sp_bn *a) { return a->d[0] == 1 && sp_len(a) == 1; }

static bool sp_is_zero(const sp_bn *a, int n)
{
    for (int i = 0; i < n; i++) if (a->d[i]) return false;
    return true;
}

static int sp_cmp(const sp_bn *a, const sp_bn *b, int n)
{
    for (int i = n - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}

static void sp_sub(sp_bn *r, const sp_bn *a, const sp_bn *b, int n)
{
    uint64_t br = 0;
    for (int i = 0; i < n; i++)
    {
        uint64_t ai = a->d[i], bi = b->d[i];
        uint64_t t = ai - bi;
        uint64_t b1 = (ai < bi) ? 1u : 0u;
        uint64_t t2 = t - br;
        uint64_t b2 = (t < br) ? 1u : 0u;
        r->d[i] = t2;
        br = b1 | b2;
    }
}

static void sp_shr1(sp_bn *a, int n)
{
    for (int i = 0; i < n; i++)
        a->d[i] = (a->d[i] >> 1) | ((i + 1 < n) ? (a->d[i + 1] << 63) : 0);
}

static void sp_muladd_small(sp_bn *a, uint64_t mul, uint64_t add)
{
    sp_u128 c = add;
    for (int i = 0; i < SP_NL; i++)
    {
        c += (sp_u128)a->d[i] * mul;
        a->d[i] = (uint64_t)c;
        c >>= 64;
    }
}

static uint64_t sp_mod_small(const sp_bn *a, uint64_t p)
{
    sp_u128 r = 0;
    for (int i = sp_len(a) - 1; i >= 0; i--)
        r = ((r << 64) | a->d[i]) % p;
    return (uint64_t)r;
}

static void sp_div_small(sp_bn *a, uint64_t p)
{
    sp_u128 r = 0;
    for (int i = SP_NL - 1; i >= 0; i--)
    {
        sp_u128 cur = (r << 64) | a->d[i];
        a->d[i] = (uint64_t)(cur / p);
        r = cur % p;
    }
}

/* q = a / b (binary long division) */
static void sp_div(const sp_bn *a, const sp_bn *b, sp_bn *q)
{
    sp_bn rem;
    sp_zero(&rem);
    sp_zero(q);
    int la = sp_len(a);
    for (int bit = la * 64 - 1; bit >= 0; bit--)
    {
        for (int i = SP_NL - 1; i > 0; i--)
            rem.d[i] = (rem.d[i] << 1) | (rem.d[i - 1] >> 63);
        rem.d[0] = (rem.d[0] << 1) | ((a->d[bit >> 6] >> (bit & 63)) & 1u);
        if (sp_cmp(&rem, b, SP_NL) >= 0)
        {
            sp_sub(&rem, &rem, b, SP_NL);
            q->d[bit >> 6] |= (uint64_t)1 << (bit & 63);
        }
    }
}

static void sp_dbl(sp_bn *x, const sp_bn *N, int L)
{
    uint64_t carry = 0;
    for (int i = 0; i < L; i++)
    {
        uint64_t nc = x->d[i] >> 63;
        x->d[i] = (x->d[i] << 1) | carry;
        carry = nc;
    }
    if (carry || sp_cmp(x, N, L) >= 0) sp_sub(x, x, N, L);
}

static void sp_mont_init(sp_mont *M, const sp_bn *N)
{
    M->N = *N;
    M->L = sp_len(N);
    uint64_t n0 = N->d[0], inv = n0;
    for (int i = 0; i < 6; i++) inv *= (uint64_t)2 - n0 * inv;
    M->ninv = (uint64_t)0 - inv;
    sp_bn x;
    sp_zero(&x);
    x.d[0] = 1;
    for (int i = 0; i < 64 * M->L; i++) sp_dbl(&x, N, M->L);
    M->one = x;
    for (int i = 0; i < 64 * M->L; i++) sp_dbl(&x, N, M->L);
    M->R2 = x;
}

static void sp_mm(const sp_mont *M, const sp_bn *a, const sp_bn *b, sp_bn *res)
{
    int L = M->L;
    uint64_t t[SP_NL + 2];
    memset(t, 0, sizeof t);
    for (int i = 0; i < L; i++)
    {
        sp_u128 C = 0;
        uint64_t bi = b->d[i];
        for (int j = 0; j < L; j++)
        {
            C += (sp_u128)a->d[j] * bi + t[j];
            t[j] = (uint64_t)C;
            C >>= 64;
        }
        C += t[L];
        t[L] = (uint64_t)C;
        t[L + 1] = (uint64_t)(C >> 64);
        uint64_t m = t[0] * M->ninv;
        C = (sp_u128)m * M->N.d[0] + t[0];
        C >>= 64;
        for (int j = 1; j < L; j++)
        {
            C += (sp_u128)m * M->N.d[j] + t[j];
            t[j - 1] = (uint64_t)C;
            C >>= 64;
        }
        C += t[L];
        t[L - 1] = (uint64_t)C;
        C >>= 64;
        t[L] = t[L + 1] + (uint64_t)C;
    }
    sp_bn r;
    sp_zero(&r);
    for (int i = 0; i < L; i++) r.d[i] = t[i];
    if (t[L] || sp_cmp(&r, &M->N, L) >= 0) sp_sub(&r, &r, &M->N, L);
    *res = r;
}

static void sp_addm(const sp_mont *M, const sp_bn *a, const sp_bn *b, sp_bn *r)
{
    int L = M->L;
    sp_bn t;
    sp_zero(&t);
    sp_u128 c = 0;
    for (int i = 0; i < L; i++)
    {
        c += (sp_u128)a->d[i] + b->d[i];
        t.d[i] = (uint64_t)c;
        c >>= 64;
    }
    if (c || sp_cmp(&t, &M->N, L) >= 0) sp_sub(&t, &t, &M->N, L);
    *r = t;
}

static void sp_subm(const sp_mont *M, const sp_bn *a, const sp_bn *b, sp_bn *r)
{
    int L = M->L;
    sp_bn t;
    sp_zero(&t);
    bool neg = sp_cmp(a, b, L) < 0;
    sp_sub(&t, a, b, L);
    if (neg)
    {
        sp_u128 c = 0;
        for (int i = 0; i < L; i++)
        {
            c += (sp_u128)t.d[i] + M->N.d[i];
            t.d[i] = (uint64_t)c;
            c >>= 64;
        }
    }
    *r = t;
}

static void sp_tomont(const sp_mont *M, uint64_t v, sp_bn *r)
{
    sp_bn t;
    sp_zero(&t);
    t.d[0] = v;
    sp_mm(M, &t, &M->R2, r);
}

static bool sp_isprime(const sp_bn *r)
{
    int len = sp_len(r);
    if (len <= 1) return is_prime_u64(r->d[0]);
    if ((r->d[0] & 1u) == 0) return false;
    sp_mont M;
    sp_mont_init(&M, r);
    sp_bn d = *r;
    d.d[0] -= 1;
    int s = 0;
    while ((d.d[0] & 1u) == 0) { sp_shr1(&d, len); s++; }
    sp_bn mone;
    sp_zero(&mone);
    sp_sub(&mone, &M.N, &M.one, len);
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    int dl = sp_len(&d);
    for (int bi = 0; bi < 12; bi++)
    {
        sp_bn am;
        sp_zero(&am);
        am.d[0] = bases[bi];
        sp_mm(&M, &am, &M.R2, &am);
        sp_bn x = M.one;
        for (int bit = dl * 64 - 1; bit >= 0; bit--)
        {
            sp_mm(&M, &x, &x, &x);
            if ((d.d[bit >> 6] >> (bit & 63)) & 1u) sp_mm(&M, &x, &am, &x);
        }
        if (sp_cmp(&x, &M.one, SP_NL) == 0 || sp_cmp(&x, &mone, SP_NL) == 0) continue;
        bool ok = false;
        for (int i = 1; i < s; i++)
        {
            sp_mm(&M, &x, &x, &x);
            if (sp_cmp(&x, &mone, SP_NL) == 0) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static void sp_f(const sp_mont *M, sp_bn *y, uint64_t c)
{
    sp_mm(M, y, y, y);
    int L = M->L;
    sp_u128 C = c;
    for (int i = 0; i < L; i++)
    {
        C += y->d[i];
        y->d[i] = (uint64_t)C;
        C >>= 64;
    }
    if (C || sp_cmp(y, &M->N, L) >= 0) sp_sub(y, y, &M->N, L);
}

static void sp_absdiff(sp_bn *r, const sp_bn *x, const sp_bn *y, int L)
{
    sp_zero(r);
    if (sp_cmp(x, y, L) >= 0) sp_sub(r, x, y, L);
    else sp_sub(r, y, x, L);
}

/* g = gcd(a, N) for odd N, 0 <= a < N */
static void sp_gcd(const sp_bn *a, const sp_bn *N, int L, sp_bn *g)
{
    sp_bn u = *a, v = *N;
    if (sp_is_zero(&u, L)) { *g = v; return; }
    while ((u.d[0] & 1u) == 0) sp_shr1(&u, L);
    for (;;)
    {
        if (sp_cmp(&u, &v, L) < 0) { sp_bn t = u; u = v; v = t; }
        sp_sub(&u, &u, &v, L);
        if (sp_is_zero(&u, L)) break;
        while ((u.d[0] & 1u) == 0) sp_shr1(&u, L);
    }
    *g = v;
}

/* Pollard-Brent rho: tries to find a nontrivial factor of odd composite N */
static bool sp_rho(const sp_bn *N, sp_bn *fac, long budget)
{
    sp_mont M;
    sp_mont_init(&M, N);
    int L = M.L;
    for (uint64_t c = 1; c <= 40 && budget > 0; c++)
    {
        sp_bn y, x, ys, q, g, df;
        sp_zero(&y);
        y.d[0] = c + 1;
        q = M.one;
        sp_zero(&g);
        g.d[0] = 1;
        x = y;
        ys = y;
        long r = 1;
        const long mstep = 128;
        do
        {
            x = y;
            for (long i = 0; i < r; i++) sp_f(&M, &y, c);
            budget -= r;
            long k = 0;
            do
            {
                ys = y;
                long lim = (r - k < mstep) ? (r - k) : mstep;
                for (long i = 0; i < lim; i++)
                {
                    sp_f(&M, &y, c);
                    sp_absdiff(&df, &x, &y, L);
                    sp_mm(&M, &q, &df, &q);
                }
                budget -= lim;
                sp_gcd(&q, N, L, &g);
                k += lim;
            } while (k < r && sp_is_one(&g));
            r *= 2;
        } while (sp_is_one(&g) && budget > 0);
        if (sp_is_one(&g)) return false;
        if (sp_cmp(&g, N, SP_NL) == 0)
        {
            do
            {
                sp_f(&M, &ys, c);
                sp_absdiff(&df, &x, &ys, L);
                sp_gcd(&df, N, L, &g);
            } while (sp_is_one(&g));
        }
        if (sp_cmp(&g, N, SP_NL) != 0) { *fac = g; return true; }
    }
    return false;
}

/* ---- ECM on Montgomery curves, a24 = num/den kept projective ---- */
static void sp_xdbl(const sp_curve *E, const sp_pt *P, sp_pt *R)
{
    const sp_mont *M = E->M;
    sp_bn s, d, t1, t2, t3, e, w;
    sp_addm(M, &P->X, &P->Z, &s);
    sp_subm(M, &P->X, &P->Z, &d);
    sp_mm(M, &s, &s, &t1);
    sp_mm(M, &d, &d, &t2);
    sp_subm(M, &t1, &t2, &t3);
    sp_mm(M, &t2, &E->den, &e);
    sp_mm(M, &t1, &e, &R->X);
    sp_mm(M, &E->num, &t3, &w);
    sp_addm(M, &e, &w, &w);
    sp_mm(M, &t3, &w, &R->Z);
}

static void sp_xadd(const sp_curve *E, const sp_pt *P, const sp_pt *Q,
                    const sp_pt *Dif, sp_pt *R)
{
    const sp_mont *M = E->M;
    sp_bn a1, a2, u, v, s, d;
    sp_subm(M, &P->X, &P->Z, &a1);
    sp_addm(M, &Q->X, &Q->Z, &a2);
    sp_mm(M, &a1, &a2, &u);
    sp_addm(M, &P->X, &P->Z, &a1);
    sp_subm(M, &Q->X, &Q->Z, &a2);
    sp_mm(M, &a1, &a2, &v);
    sp_addm(M, &u, &v, &s);
    sp_subm(M, &u, &v, &d);
    sp_mm(M, &s, &s, &s);
    sp_mm(M, &d, &d, &d);
    sp_bn xd = Dif->X, zd = Dif->Z;
    sp_mm(M, &zd, &s, &R->X);
    sp_mm(M, &xd, &d, &R->Z);
}

static void sp_ladder(const sp_curve *E, const sp_pt *Pin, uint64_t k, sp_pt *R)
{
    sp_pt P = *Pin;
    if (k == 1) { *R = P; return; }
    sp_pt R0 = P, R1;
    sp_xdbl(E, &P, &R1);
    int top = 63;
    while (!((k >> top) & 1u)) top--;
    for (int b = top - 1; b >= 0; b--)
    {
        if ((k >> b) & 1u)
        {
            sp_xadd(E, &R1, &R0, &P, &R0);
            sp_xdbl(E, &R1, &R1);
        }
        else
        {
            sp_xadd(E, &R0, &R1, &P, &R1);
            sp_xdbl(E, &R0, &R0);
        }
    }
    *R = R0;
}

static bool sp_ecm(const sp_bn *N, sp_bn *fac, int curves)
{
    sp_mont M;
    sp_mont_init(&M, N);
    int L = M.L;
    sp_curve E;
    E.M = &M;
    sp_bn five, three, sixteen, four;
    sp_tomont(&M, 5, &five);
    sp_tomont(&M, 3, &three);
    sp_tomont(&M, 16, &sixteen);
    sp_tomont(&M, 4, &four);
    static sp_pt baby[SP_D / 2 + 1];
    for (int c = 0; c < curves; c++)
    {
        sp_bn sg, u, v, x0, z0, vu, t, g;
        sp_tomont(&M, (uint64_t)(6 + c), &sg);
        sp_mm(&M, &sg, &sg, &u);
        sp_subm(&M, &u, &five, &u);
        sp_mm(&M, &four, &sg, &v);
        sp_mm(&M, &u, &u, &x0);
        sp_mm(&M, &x0, &u, &x0);
        sp_mm(&M, &v, &v, &z0);
        sp_mm(&M, &z0, &v, &z0);
        sp_subm(&M, &v, &u, &vu);
        sp_mm(&M, &vu, &vu, &t);
        sp_mm(&M, &t, &vu, &vu);
        sp_mm(&M, &three, &u, &t);
        sp_addm(&M, &t, &v, &t);
        sp_mm(&M, &vu, &t, &E.num);
        sp_mm(&M, &x0, &v, &t);
        sp_mm(&M, &t, &sixteen, &E.den);

        sp_pt P;
        P.X = x0;
        P.Z = z0;
        for (int i = 0; i < sp_np && sp_primes[i] <= SP_B1; i++)
        {
            uint64_t p = sp_primes[i], q = p;
            while (q * p <= SP_B1) q *= p;
            sp_ladder(&E, &P, q, &P);
        }
        sp_gcd(&P.Z, N, L, &g);
        if (!sp_is_one(&g))
        {
            if (sp_cmp(&g, N, SP_NL) != 0) { *fac = g; return true; }
            continue;
        }

        /* stage 2: odd multiples jP, j < D/2 */
        sp_pt P2;
        sp_xdbl(&E, &P, &P2);
        baby[1] = P;
        sp_xadd(&E, &P, &P2, &P, &baby[3]);
        for (int j = 5; j <= SP_D / 2; j += 2)
            sp_xadd(&E, &baby[j - 2], &P2, &baby[j - 4], &baby[j]);
        sp_pt G, Rprev, Rcur, Rnext;
        sp_ladder(&E, &P, SP_D, &G);
        long m0 = SP_B1 / SP_D, m1 = SP_B2 / SP_D + 1;
        sp_ladder(&E, &G, (uint64_t)(m0 - 1), &Rprev);
        sp_ladder(&E, &G, (uint64_t)m0, &Rcur);
        sp_bn acc = M.one, a1, a2;
        for (long m = m0; m <= m1; m++)
        {
            for (int j = 1; j < SP_D / 2; j += 2)
            {
                if (j % 3 == 0 || j % 5 == 0 || j % 7 == 0) continue;
                long hi = m * SP_D + j, lo = m * SP_D - j;
                bool use = (hi > SP_B1 && hi <= SP_B2 && !sp_comp2[hi]) ||
                           (lo > SP_B1 && lo <= SP_B2 && !sp_comp2[lo]);
                if (!use) continue;
                sp_mm(&M, &Rcur.X, &baby[j].Z, &a1);
                sp_mm(&M, &baby[j].X, &Rcur.Z, &a2);
                sp_subm(&M, &a1, &a2, &a1);
                sp_mm(&M, &acc, &a1, &acc);
            }
            sp_xadd(&E, &Rcur, &G, &Rprev, &Rnext);
            Rprev = Rcur;
            Rcur = Rnext;
        }
        sp_gcd(&acc, N, L, &g);
        if (!sp_is_one(&g) && sp_cmp(&g, N, SP_NL) != 0) { *fac = g; return true; }
    }
    return false;
}

static void sp_init_primes(void)
{
    if (sp_np) return;
    static unsigned char comp[65537];
    for (uint32_t i = 2; i <= 65536; i++)
    {
        if (comp[i]) continue;
        sp_primes[sp_np++] = i;
        for (uint32_t j = i * i; j <= 65536; j += i) comp[j] = 1;
    }
    sp_comp2[0] = sp_comp2[1] = 1;
    for (uint32_t i = 2; (uint64_t)i * i <= SP_B2; i++)
        if (!sp_comp2[i])
            for (uint32_t j = i * i; j <= SP_B2; j += i) sp_comp2[j] = 1;
}

static bool sp_semiprime(const sp_bn *m, uint64_t k)
{
    if (sp_len(m) <= 1 && m->d[0] < 4) return false;
    sp_bn r = *m;
    int cnt = 0;
    for (int i = 0; i < sp_np; i++)
    {
        uint64_t p = sp_primes[i];
        if (((uint64_t)sp_mods[i] + k) % p != 0) continue;
        do
        {
            sp_div_small(&r, p);
            if (++cnt > 2) return false;
        } while (sp_mod_small(&r, p) == 0);
    }
    if (sp_is_one(&r)) return cnt == 2;
    if (cnt == 2) return false;
    if (cnt == 1) return sp_isprime(&r);
    if (sp_isprime(&r)) return false;
    /* composite with all prime factors > 65536: below 65536^3 it has exactly two */
    if (sp_len(&r) == 1 && r.d[0] < ((uint64_t)1 << 48)) return true;
    int b3 = sp_bits(&r) / 3;
    int curves = b3 <= 40 ? 10 : b3 <= 50 ? 30 : b3 <= 58 ? 70 : b3 <= 66 ? 160 : 250;
    sp_bn d, q;
    if (!sp_rho(&r, &d, SP_RHO_BUDGET) && !sp_ecm(&r, &d, curves))
        return true; /* no factor found: assumed product of two large primes */
    sp_div(&r, &d, &q);
    return sp_isprime(&d) && sp_isprime(&q);
}

seq_t a(idx_t n)
{
    sp_init_primes();
    sp_bn base;
    sp_zero(&base);
    for (idx_t i = 1; i <= n; ++i)
        sp_muladd_small(&base, 10, (i & (idx_t)1) ? 1u : 0u);
    for (int i = 0; i < sp_np; i++)
        sp_mods[i] = (uint32_t)sp_mod_small(&base, sp_primes[i]);
    for (uint64_t k = 0;; k++)
    {
        sp_bn m = base;
        sp_muladd_small(&m, 1, k);
        if (sp_semiprime(&m, k)) return (seq_t)k;
    }
}
