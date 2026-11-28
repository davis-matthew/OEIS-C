/*
 * A071297  Number of n-digit terms of A070153.
 * https://oeis.org/A071297
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = #{ divisor pairs B*A = 10^n*(10^n-1), B < A, A-B odd, A+B
 *            >= 2*10^n+1, 10^(n-1) <= (A-B+1)/2 < 10^n }; each pair gives y =
 *            (A-B+1)/2, x = (A+B+1)/2 - 10^n. Search over the divisors of
 *            10^n-1 (factored by trial division, a table of known repunit
 *            prime factors checked by exact division, and...
 * Range:     u8 n <= 17, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   gcd_u128, is_prime_u128, mulmod_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u128.h"
#include "../utils/mulmod_u128.h"
#include "../utils/gcd_u128.h"

#define A071297_BL 24
#define A071297_MAXF 64
#define A071297_MAXE 32
#define A071297_MAXD 110

typedef struct { uint32_t w[A071297_BL]; } A071297_bn;

static void A071297_zero(A071297_bn *a) { for (int i = 0; i < A071297_BL; i++) a->w[i] = 0; }
static void A071297_set64(A071297_bn *a, uint64_t v) { A071297_zero(a); a->w[0] = (uint32_t)v; a->w[1] = (uint32_t)(v >> 32); }
static int A071297_len(const A071297_bn *a) { int i = A071297_BL; while (i > 0 && a->w[i - 1] == 0) i--; return i; }
static int A071297_cmp(const A071297_bn *a, const A071297_bn *b)
{
    for (int i = A071297_BL - 1; i >= 0; i--)
        if (a->w[i] != b->w[i]) return a->w[i] < b->w[i] ? -1 : 1;
    return 0;
}
static void A071297_muls(A071297_bn *a, uint32_t m)
{
    uint64_t c = 0;
    for (int i = 0; i < A071297_BL; i++) { uint64_t t = (uint64_t)a->w[i] * m + c; a->w[i] = (uint32_t)t; c = t >> 32; }
}
static void A071297_adds(A071297_bn *a, uint32_t m)
{
    uint64_t c = m;
    for (int i = 0; c && i < A071297_BL; i++) { uint64_t t = (uint64_t)a->w[i] + c; a->w[i] = (uint32_t)t; c = t >> 32; }
}
static void A071297_add(A071297_bn *r, const A071297_bn *a, const A071297_bn *b)
{
    uint64_t c = 0;
    for (int i = 0; i < A071297_BL; i++) { uint64_t t = (uint64_t)a->w[i] + b->w[i] + c; r->w[i] = (uint32_t)t; c = t >> 32; }
}
static void A071297_sub(A071297_bn *r, const A071297_bn *a, const A071297_bn *b)
{
    uint64_t br = 0;
    for (int i = 0; i < A071297_BL; i++) {
        uint64_t t = (uint64_t)a->w[i] - (uint64_t)b->w[i] - br;
        r->w[i] = (uint32_t)t; br = (t >> 32) ? 1 : 0;
    }
}
static void A071297_mul(A071297_bn *r, const A071297_bn *a, const A071297_bn *b)
{
    A071297_bn t; A071297_zero(&t);
    int la = A071297_len(a), lb = A071297_len(b);
    for (int i = 0; i < la; i++) {
        uint64_t c = 0;
        for (int j = 0; j < lb && i + j < A071297_BL; j++) {
            uint64_t cur = (uint64_t)a->w[i] * b->w[j] + t.w[i + j] + c;
            t.w[i + j] = (uint32_t)cur; c = cur >> 32;
        }
        if (i + lb < A071297_BL) t.w[i + lb] = (uint32_t)c;
    }
    *r = t;
}
static uint32_t A071297_mods(const A071297_bn *a, uint32_t m)
{
    uint64_t r = 0;
    for (int i = A071297_len(a) - 1; i >= 0; i--) r = ((r << 32) | a->w[i]) % m;
    return (uint32_t)r;
}
static void A071297_divs(A071297_bn *a, uint32_t m)
{
    uint64_t r = 0;
    for (int i = A071297_BL - 1; i >= 0; i--) {
        uint64_t cur = (r << 32) | a->w[i];
        a->w[i] = (uint32_t)(cur / m); r = cur % m;
    }
}
static int A071297_bitlen(const A071297_bn *a)
{
    int l = A071297_len(a);
    if (!l) return 0;
    uint32_t t = a->w[l - 1]; int b = 0;
    while (t) { b++; t >>= 1; }
    return (l - 1) * 32 + b;
}
static void A071297_shl1(A071297_bn *a)
{
    for (int i = A071297_BL - 1; i > 0; i--) a->w[i] = (a->w[i] << 1) | (a->w[i - 1] >> 31);
    a->w[0] <<= 1;
}
/* q = a / b; returns 1 if remainder is zero */
static int A071297_divmod(A071297_bn *q, const A071297_bn *a, const A071297_bn *b)
{
    A071297_bn r, qq; A071297_zero(&r); A071297_zero(&qq);
    for (int i = A071297_bitlen(a) - 1; i >= 0; i--) {
        A071297_shl1(&r);
        r.w[0] |= (a->w[i >> 5] >> (i & 31)) & 1u;
        if (A071297_cmp(&r, b) >= 0) { A071297_sub(&r, &r, b); qq.w[i >> 5] |= 1u << (i & 31); }
    }
    *q = qq;
    return A071297_len(&r) == 0;
}
static void A071297_from128(A071297_bn *a, unsigned __int128 v)
{
    A071297_zero(a);
    for (int i = 0; i < 4; i++) a->w[i] = (uint32_t)(v >> (32 * i));
}
static unsigned __int128 A071297_to128(const A071297_bn *a)
{
    unsigned __int128 v = 0;
    for (int i = 3; i >= 0; i--) v = (v << 32) | a->w[i];
    return v;
}
static int A071297_isone(const A071297_bn *a) { return A071297_len(a) == 1 && a->w[0] == 1; }

static A071297_bn A071297_fp[A071297_MAXF];
static int A071297_fe[A071297_MAXF];
static int A071297_nf;

static void A071297_addf(const A071297_bn *p, int e)
{
    for (int i = 0; i < A071297_nf; i++)
        if (A071297_cmp(&A071297_fp[i], p) == 0) { A071297_fe[i] += e; return; }
    if (A071297_nf < A071297_MAXF) { A071297_fp[A071297_nf] = *p; A071297_fe[A071297_nf] = e; A071297_nf++; }
}

static unsigned __int128 A071297_rho(unsigned __int128 n)
{
    if (n % 2 == 0) return 2;
    for (unsigned __int128 c = 1;; c++) {
        unsigned __int128 x = 2, y = 2, g = 1;
        while (g == 1) {
            x = (mulmod_u128(x, x, n) + c) % n;
            y = (mulmod_u128(y, y, n) + c) % n;
            y = (mulmod_u128(y, y, n) + c) % n;
            g = gcd_u128(x > y ? x - y : y - x, n);
        }
        if (g != n) return g;
    }
}

static void A071297_factor128(unsigned __int128 n)
{
    if (n == 1) return;
    if (is_prime_u128(n)) { A071297_bn p; A071297_from128(&p, n); A071297_addf(&p, 1); return; }
    unsigned __int128 d = A071297_rho(n);
    A071297_factor128(d);
    A071297_factor128(n / d);
}

/* Known large prime factors of repunits; each is verified by exact division. */
static const char *const A071297_tab[] = {
    "333667","513239","265371653","909091","2906161","5882353","2071723","5363222357",
    "1111111111111111111","10838689","99990001","182521213001","1058313049",
    "440334654777631","121499449","77843839397","6943319","57336415063790604359",
    "1344628210313298373","21993833369","123551","102598800232111471","999999000001",
    "2028119","247629013","2212394296770203368013","909090909090909091",
    "900900900900990990990991","1676321","5964848081","538987",
    "201763709900322803748657942361","459691","1527791","1963506722254397",
    "2140992015395526641","1052788969","1056689261","238681","4185502830133110721",
    "549797184491917","11111111111111111111111","35121409",
    "316362908763458525001406154038726382279","9999999900000001","505885997",
    "1976730144598190963568023014679333","78875943472201","210631","52986961",
    "13168164561429877","1900381976777332243781","1659431","1325815267337711173",
    "47198858799491425660200071","70541929","14175966169"
};

static void A071297_factorN(const A071297_bn *N)
{
    A071297_nf = 0;
    A071297_bn rem = *N;
    for (uint32_t k = 3; k <= 100000; k += 2) {
        if (A071297_isone(&rem)) break;
        if (A071297_len(&rem) <= 2) {
            uint64_t v = (uint64_t)rem.w[0] | ((uint64_t)rem.w[1] << 32);
            if ((uint64_t)k * k > v) break;
        }
        if (A071297_mods(&rem, k) == 0) {
            int e = 0;
            while (A071297_mods(&rem, k) == 0) { A071297_divs(&rem, k); e++; }
            A071297_bn p; A071297_set64(&p, k);
            A071297_addf(&p, e);
        }
    }
    int nt = (int)(sizeof(A071297_tab) / sizeof(A071297_tab[0]));
    for (int t = 0; t < nt && !A071297_isone(&rem); t++) {
        A071297_bn p; A071297_zero(&p);
        for (const char *s = A071297_tab[t]; *s; s++) { A071297_muls(&p, 10); A071297_adds(&p, (uint32_t)(*s - '0')); }
        int e = 0;
        while (A071297_cmp(&p, &rem) <= 0) {
            A071297_bn q;
            if (!A071297_divmod(&q, &rem, &p)) break;
            rem = q; e++;
        }
        if (e) A071297_addf(&p, e);
    }
    if (!A071297_isone(&rem)) {
        if (A071297_len(&rem) <= 4) A071297_factor128(A071297_to128(&rem));
        else A071297_addf(&rem, 1);
    }
}

static A071297_bn A071297_P, A071297_P2, A071297_P2p1, A071297_P10x2, A071297_pw2d;
static A071297_bn A071297_pow5[A071297_MAXD + 1];
static int A071297_d;
static long long A071297_cnt;

static void A071297_process(const A071297_bn *g, const A071297_bn *h)
{
    int d = A071297_d;
    for (int s = 0; s < 2; s++) {
        int a2 = s ? d : 0;
        A071297_bn B = *g;
        if (a2) A071297_mul(&B, &B, &A071297_pw2d);
        if (A071297_cmp(&B, &A071297_P) >= 0) continue;
        int b = 0;
        while (b < d) {
            A071297_bn T = B; A071297_muls(&T, 5);
            if (A071297_cmp(&T, &A071297_P) >= 0) break;
            B = T; b++;
        }
        A071297_bn A = *h;
        if (!a2) A071297_mul(&A, &A, &A071297_pw2d);
        A071297_mul(&A, &A, &A071297_pow5[d - b]);
        if (A071297_cmp(&B, &A) >= 0) continue;
        A071297_bn S; A071297_add(&S, &A, &B);
        if (A071297_cmp(&S, &A071297_P2p1) < 0) continue;
        A071297_bn D; A071297_sub(&D, &A, &B); A071297_adds(&D, 1);
        if (A071297_cmp(&D, &A071297_P2) >= 0) continue;
        if (A071297_cmp(&D, &A071297_P10x2) < 0) continue;
        A071297_cnt++;
    }
}

static void A071297_rec(int i, const A071297_bn *g, const A071297_bn *h)
{
    if (A071297_cmp(g, &A071297_P) >= 0) return;
    if (i == A071297_nf) { A071297_process(g, h); return; }
    int E = A071297_fe[i];
    if (E > A071297_MAXE) E = A071297_MAXE;
    A071297_bn hp[A071297_MAXE + 1];
    hp[0] = *h;
    for (int j = 1; j <= E; j++) A071297_mul(&hp[j], &hp[j - 1], &A071297_fp[i]);
    A071297_bn gg = *g;
    for (int e = 0; e <= E; e++) {
        A071297_rec(i + 1, &gg, &hp[E - e]);
        if (e == E) break;
        A071297_mul(&gg, &gg, &A071297_fp[i]);
        if (A071297_cmp(&gg, &A071297_P) >= 0) break;
    }
}

static long long A071297_cache[A071297_MAXD + 1];
static bool A071297_have[A071297_MAXD + 1];

seq_t a(idx_t n)
{
    if (n == 0 || n > A071297_MAXD) return 0;
    int d = (int)n;
    if (A071297_have[d]) return (seq_t)A071297_cache[d];
    A071297_d = d;

    A071297_bn one; A071297_set64(&one, 1);
    A071297_set64(&A071297_P, 1);
    for (int i = 0; i < d; i++) A071297_muls(&A071297_P, 10);
    A071297_set64(&A071297_P10x2, 2);
    for (int i = 0; i < d - 1; i++) A071297_muls(&A071297_P10x2, 10);
    A071297_P2 = A071297_P; A071297_muls(&A071297_P2, 2);
    A071297_P2p1 = A071297_P2; A071297_adds(&A071297_P2p1, 1);
    A071297_set64(&A071297_pw2d, 1);
    for (int i = 0; i < d; i++) A071297_muls(&A071297_pw2d, 2);
    A071297_set64(&A071297_pow5[0], 1);
    for (int i = 1; i <= d; i++) { A071297_pow5[i] = A071297_pow5[i - 1]; A071297_muls(&A071297_pow5[i], 5); }

    A071297_bn N; A071297_sub(&N, &A071297_P, &one);
    A071297_factorN(&N);

    A071297_cnt = 0;
    A071297_rec(0, &one, &one);

    A071297_cache[d] = A071297_cnt;
    A071297_have[d] = true;
    return (seq_t)A071297_cnt;
}
