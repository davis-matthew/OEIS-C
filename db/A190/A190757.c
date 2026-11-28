/*
 * A190757  Lucas Aurifeuillian primitive part A of Lucas(10*n - 5).
 * https://oeis.org/A190757
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = GCD(A061447(10*n-5), A027941(n-1)*A106729(n-1) + 1),
 *            where A027941(n-1)*A106729(n-1) + 1 = 5*F^2 - 5*F + 1 with F =
 *            Fibonacci(2n-1), and with k = 2n-1, the primitive part is
 *            A061447(5k) = Prod_{e|k, k/e squarefree, 5 does not divide k/e}
 *            (A_e*B_e)^mu(k/e), where A_e = 5*F(e)^2 - 5*F(e) + 1...
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 26, u128 n <= 48,
 *            big any n
 * Validated: full, pass, 250 terms through n = 250 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define LB 320
typedef struct { uint32_t d[LB]; } bigx;

static void bx_set(bigx *r, uint64_t v) {
    for (int i = 0; i < LB; ++i) r->d[i] = 0;
    r->d[0] = (uint32_t)v;
    r->d[1] = (uint32_t)(v >> 32);
}
static int bx_len(const bigx *a) {
    int l = LB;
    while (l > 0 && a->d[l - 1] == 0) --l;
    return l;
}
static int bx_zero(const bigx *a) { return bx_len(a) == 0; }
static int bx_cmp(const bigx *a, const bigx *b) {
    for (int i = LB - 1; i >= 0; --i) {
        if (a->d[i] != b->d[i]) return a->d[i] > b->d[i] ? 1 : -1;
    }
    return 0;
}
static void bx_add(bigx *r, const bigx *a, const bigx *b) {
    uint64_t c = 0;
    for (int i = 0; i < LB; ++i) {
        uint64_t s = (uint64_t)a->d[i] + b->d[i] + c;
        r->d[i] = (uint32_t)s;
        c = s >> 32;
    }
}
static void bx_sub(bigx *r, const bigx *a, const bigx *b) { /* a >= b */
    int64_t br = 0;
    for (int i = 0; i < LB; ++i) {
        int64_t s = (int64_t)a->d[i] - (int64_t)b->d[i] - br;
        if (s < 0) { s += ((int64_t)1 << 32); br = 1; } else br = 0;
        r->d[i] = (uint32_t)s;
    }
}
static void bx_mul(bigx *r, const bigx *a, const bigx *b) {
    bigx t;
    for (int i = 0; i < LB; ++i) t.d[i] = 0;
    int la = bx_len(a), lb = bx_len(b);
    for (int i = 0; i < la; ++i) {
        uint64_t carry = 0;
        for (int j = 0; j < lb && i + j < LB; ++j) {
            uint64_t cur = (uint64_t)t.d[i + j] + (uint64_t)a->d[i] * b->d[j] + carry;
            t.d[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        if (i + lb < LB) t.d[i + lb] = (uint32_t)carry;
    }
    for (int i = 0; i < LB; ++i) r->d[i] = t.d[i];
}
static void bx_shr1(bigx *a) {
    for (int i = 0; i < LB - 1; ++i) a->d[i] = (a->d[i] >> 1) | (a->d[i + 1] << 31);
    a->d[LB - 1] >>= 1;
}
static void bx_shl1(bigx *a) {
    for (int i = LB - 1; i > 0; --i) a->d[i] = (a->d[i] << 1) | (a->d[i - 1] >> 31);
    a->d[0] <<= 1;
}
static void bx_gcd(bigx *r, const bigx *a, const bigx *b) {
    bigx x = *a, y = *b;
    if (bx_zero(&x)) { *r = y; return; }
    if (bx_zero(&y)) { *r = x; return; }
    int sh = 0;
    while (!(x.d[0] & 1) && !(y.d[0] & 1)) { bx_shr1(&x); bx_shr1(&y); ++sh; }
    while (!(x.d[0] & 1)) bx_shr1(&x);
    do {
        while (!(y.d[0] & 1)) bx_shr1(&y);
        if (bx_cmp(&x, &y) > 0) { bigx t = x; x = y; y = t; }
        bx_sub(&y, &y, &x);
    } while (!bx_zero(&y));
    while (sh-- > 0) bx_shl1(&x);
    *r = x;
}
/* exact division q = a / d (d != 0) by shift-subtract */
static void bx_div(bigx *q, const bigx *a, const bigx *d) {
    bigx rem, qq;
    bx_set(&rem, 0);
    bx_set(&qq, 0);
    int l = bx_len(a);
    if (l > 0) {
        int nb = 32 * (l - 1);
        uint32_t top = a->d[l - 1];
        while (top) { ++nb; top >>= 1; }
        for (int i = nb - 1; i >= 0; --i) {
            bx_shl1(&rem);
            rem.d[0] |= (a->d[i >> 5] >> (i & 31)) & 1u;
            if (bx_cmp(&rem, d) >= 0) {
                bx_sub(&rem, &rem, d);
                qq.d[i >> 5] |= (uint32_t)1 << (i & 31);
            }
        }
    }
    *q = qq;
}

static void bx_fib(idx_t e, bigx *f) {
    bigx x, y, z;
    bx_set(&x, 1);
    bx_set(&y, 1);
    for (idx_t i = 3; i <= e; ++i) {
        bx_add(&z, &x, &y);
        x = y;
        y = z;
    }
    *f = y;
}
/* A = 5F^2 - 5F + 1 (sgn = -1), B = 5F^2 + 5F + 1 (sgn = +1) */
static void bx_quad(const bigx *f, int sgn, bigx *r) {
    bigx one, five, g, t;
    bx_set(&one, 1);
    bx_set(&five, 5);
    if (sgn > 0) bx_add(&g, f, &one); else bx_sub(&g, f, &one);
    bx_mul(&t, f, &g);
    bx_mul(&t, &t, &five);
    bx_add(r, &t, &one);
}

static int mu_small(uint64_t q) {
    int m = 1;
    for (uint64_t p = 2; p * p <= q; ++p) {
        if (q % p == 0) {
            q /= p;
            if (q % p == 0) return 0;
            m = -m;
        }
    }
    if (q > 1) m = -m;
    return m;
}

seq_t a(idx_t n)
{
    uint64_t k = 2 * (uint64_t)n - 1;
    bigx N, D, Ak, T, F, A, B;
    bx_set(&N, 1);
    bx_set(&D, 1);
    bx_fib((idx_t)k, &F);
    bx_quad(&F, -1, &Ak);
    for (uint64_t e = 1; e <= k; ++e) {
        if (k % e) continue;
        uint64_t q = k / e;
        if (q % 5 == 0) continue;
        int m = mu_small(q);
        if (m == 0) continue;
        bx_fib((idx_t)e, &F);
        bx_quad(&F, -1, &A);
        bx_quad(&F, 1, &B);
        bx_mul(&T, &A, &B);
        if (m > 0) bx_mul(&N, &N, &T); else bx_mul(&D, &D, &T);
    }
    bigx P, G;
    bx_div(&P, &N, &D);
    bx_gcd(&G, &P, &Ak);

    seq_t r = 0;
    int l = bx_len(&G);
    for (int i = l * 32 - 1; i >= 0; --i) {
        r = r + r;
        if ((G.d[i >> 5] >> (i & 31)) & 1u) r += 1;
    }
    return r;
}
