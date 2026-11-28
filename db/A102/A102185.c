/*
 * A102185  Iccanobirt semiprime indices (15 of 15): Indices of semiprime
 *          numbers in A102125.
 * https://oeis.org/A102185
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more, less
 * Formula:   search: a(n) = n-th index k such that A102125(k) is a semiprime,
 *            where A102125(k) = R(R(A102125(k-1)) + R(A102125(k-2)) +
 *            R(A102125(k-3))), A102125(0) = 0, A102125(1) = 0, A102125(2) =
 *            1, R = digit reversal (A004086). A102125 is computed in exact
 *            decimal; semiprimality uses trial division, Miller...
 * Range:     u8 n <= 26, u16 n <= 31, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define S185_MAXL 64
#define S185_MAXD 1200

typedef unsigned __int128 s185_u128;
typedef struct { int n; uint64_t d[S185_MAXL]; } s185_bn;
typedef struct {
    int k;
    uint64_t m[S185_MAXL];
    uint64_t minv;
    uint64_t r2[S185_MAXL];
    uint64_t one[S185_MAXL];
} s185_mont;

static int s185_sp[400];
static int s185_nsp = 0;

/* ---------- basic bignum ---------- */
static void s185_norm(s185_bn *a) { while (a->n > 0 && a->d[a->n - 1] == 0) a->n--; }
static void s185_set_u64(s185_bn *a, uint64_t v) { a->n = 0; if (v) { a->d[0] = v; a->n = 1; } }
static int s185_cmp(const s185_bn *a, const s185_bn *b)
{
    int i;
    if (a->n != b->n) return a->n < b->n ? -1 : 1;
    for (i = a->n - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}
static int s185_cmp_u64(const s185_bn *a, uint64_t v)
{
    uint64_t x;
    if (a->n > 1) return 1;
    x = a->n ? a->d[0] : 0;
    return x < v ? -1 : (x > v ? 1 : 0);
}
static bool s185_is_one(const s185_bn *a) { return a->n == 1 && a->d[0] == 1; }
static void s185_sub(s185_bn *r, const s185_bn *a, const s185_bn *b)
{
    int i, n = a->n;
    uint64_t br = 0;
    for (i = 0; i < n; i++) {
        uint64_t bi = i < b->n ? b->d[i] : 0;
        uint64_t ai = a->d[i];
        uint64_t t = ai - bi;
        uint64_t b1 = ai < bi;
        uint64_t t2 = t - br;
        uint64_t b2 = t < br;
        r->d[i] = t2;
        br = b1 | b2;
    }
    r->n = n;
    s185_norm(r);
}
static void s185_mul_small_add(s185_bn *a, uint64_t m, uint64_t c)
{
    int i;
    uint64_t carry = c;
    for (i = 0; i < a->n; i++) {
        s185_u128 p = (s185_u128)a->d[i] * m + carry;
        a->d[i] = (uint64_t)p;
        carry = (uint64_t)(p >> 64);
    }
    if (carry) a->d[a->n++] = carry;
}
static uint64_t s185_mod_small(const s185_bn *a, uint64_t p)
{
    int i;
    uint64_t r = 0;
    for (i = a->n - 1; i >= 0; i--) {
        r = ((r << 32) | (a->d[i] >> 32)) % p;
        r = ((r << 32) | (a->d[i] & 0xffffffffu)) % p;
    }
    return r;
}
static void s185_div_small(s185_bn *a, uint64_t p)
{
    int i;
    uint64_t r = 0;
    for (i = a->n - 1; i >= 0; i--) {
        uint64_t hi = (r << 32) | (a->d[i] >> 32);
        uint64_t qh = hi / p, lo, ql;
        r = hi % p;
        lo = (r << 32) | (a->d[i] & 0xffffffffu);
        ql = lo / p;
        r = lo % p;
        a->d[i] = (qh << 32) | ql;
    }
    s185_norm(a);
}
static int s185_bits(const s185_bn *a)
{
    uint64_t top;
    int b = 0;
    if (a->n == 0) return 0;
    top = a->d[a->n - 1];
    while (top) { b++; top >>= 1; }
    return 64 * (a->n - 1) + b;
}
static int s185_bit(const s185_bn *a, int i) { return (int)((a->d[i / 64] >> (i % 64)) & 1); }
static void s185_shr1(s185_bn *a)
{
    int i;
    for (i = 0; i < a->n; i++)
        a->d[i] = (a->d[i] >> 1) | (i + 1 < a->n ? a->d[i + 1] << 63 : 0);
    s185_norm(a);
}
static void s185_shl1(s185_bn *a)
{
    int i;
    uint64_t carry = 0;
    for (i = 0; i < a->n; i++) {
        uint64_t nc = a->d[i] >> 63;
        a->d[i] = (a->d[i] << 1) | carry;
        carry = nc;
    }
    if (carry) a->d[a->n++] = 1;
}
static void s185_divmod(s185_bn *q, s185_bn *r, const s185_bn *a, const s185_bn *b)
{
    int i, nb = s185_bits(a);
    q->n = a->n;
    for (i = 0; i < a->n; i++) q->d[i] = 0;
    r->n = 0;
    for (i = nb - 1; i >= 0; i--) {
        s185_shl1(r);
        if (s185_bit(a, i)) {
            if (r->n == 0) { r->d[0] = 1; r->n = 1; } else r->d[0] |= 1;
        }
        if (s185_cmp(r, b) >= 0) {
            s185_sub(r, r, b);
            q->d[i / 64] |= (uint64_t)1 << (i % 64);
        }
    }
    s185_norm(q);
}
/* gcd(x, v) with v odd */
static void s185_gcd_odd(s185_bn *g, const s185_bn *x, const s185_bn *vodd)
{
    s185_bn A, B;
    s185_bn *u = &A, *v = &B, *t;
    A = *x; B = *vodd;
    if (u->n == 0) { *g = *v; return; }
    while (u->n != 0) {
        while ((u->d[0] & 1) == 0) s185_shr1(u);
        if (s185_cmp(u, v) < 0) { t = u; u = v; v = t; }
        s185_sub(u, u, v);
    }
    *g = *v;
}

/* ---------- Montgomery arithmetic on k-limb arrays ---------- */
static bool s185_ge(const uint64_t *a, const uint64_t *b, int k)
{
    int i;
    for (i = k - 1; i >= 0; i--)
        if (a[i] != b[i]) return a[i] > b[i];
    return true;
}
static bool s185_eq(const uint64_t *a, const uint64_t *b, int k)
{
    int i;
    for (i = 0; i < k; i++) if (a[i] != b[i]) return false;
    return true;
}
static void s185_asub(uint64_t *r, const uint64_t *a, const uint64_t *b, int k)
{
    int i;
    uint64_t br = 0;
    for (i = 0; i < k; i++) {
        uint64_t ai = a[i], bi = b[i];
        uint64_t t = ai - bi;
        uint64_t b1 = ai < bi;
        uint64_t t2 = t - br;
        uint64_t b2 = t < br;
        r[i] = t2;
        br = b1 | b2;
    }
}
static void s185_addmod(uint64_t *r, const uint64_t *a, const uint64_t *b, const s185_mont *c)
{
    int i, k = c->k;
    uint64_t carry = 0;
    for (i = 0; i < k; i++) {
        s185_u128 s = (s185_u128)a[i] + b[i] + carry;
        r[i] = (uint64_t)s;
        carry = (uint64_t)(s >> 64);
    }
    if (carry || s185_ge(r, c->m, k)) s185_asub(r, r, c->m, k);
}
static void s185_mmul(uint64_t *r, const uint64_t *a, const uint64_t *b, const s185_mont *c)
{
    uint64_t t[S185_MAXL + 2];
    int i, j, k = c->k;
    const uint64_t *m = c->m;
    for (i = 0; i < k + 2; i++) t[i] = 0;
    for (i = 0; i < k; i++) {
        uint64_t cy = 0, bi = b[i], mm;
        s185_u128 p;
        for (j = 0; j < k; j++) {
            p = (s185_u128)a[j] * bi + t[j] + cy;
            t[j] = (uint64_t)p;
            cy = (uint64_t)(p >> 64);
        }
        p = (s185_u128)t[k] + cy;
        t[k] = (uint64_t)p;
        t[k + 1] = (uint64_t)(p >> 64);
        mm = t[0] * c->minv;
        p = (s185_u128)mm * m[0] + t[0];
        cy = (uint64_t)(p >> 64);
        for (j = 1; j < k; j++) {
            p = (s185_u128)mm * m[j] + t[j] + cy;
            t[j - 1] = (uint64_t)p;
            cy = (uint64_t)(p >> 64);
        }
        p = (s185_u128)t[k] + cy;
        t[k - 1] = (uint64_t)p;
        t[k] = t[k + 1] + (uint64_t)(p >> 64);
    }
    if (t[k] != 0 || s185_ge(t, m, k)) s185_asub(t, t, m, k);
    for (i = 0; i < k; i++) r[i] = t[i];
}
static void s185_dbl(uint64_t *x, const s185_mont *c)
{
    int i, k = c->k;
    uint64_t carry = x[k - 1] >> 63;
    for (i = k - 1; i >= 1; i--) x[i] = (x[i] << 1) | (x[i - 1] >> 63);
    x[0] <<= 1;
    if (carry || s185_ge(x, c->m, k)) s185_asub(x, x, c->m, k);
}
static void s185_mont_init(s185_mont *c, const s185_bn *n)
{
    int i, k = n->n;
    uint64_t inv, x[S185_MAXL];
    c->k = k;
    for (i = 0; i < k; i++) c->m[i] = n->d[i];
    inv = c->m[0];
    for (i = 0; i < 5; i++) inv *= 2 - c->m[0] * inv;
    c->minv = (uint64_t)0 - inv;
    for (i = 0; i < k; i++) x[i] = 0;
    x[0] = 1;
    for (i = 0; i < 64 * k; i++) s185_dbl(x, c);
    for (i = 0; i < k; i++) c->one[i] = x[i];
    for (i = 0; i < 64 * k; i++) s185_dbl(x, c);
    for (i = 0; i < k; i++) c->r2[i] = x[i];
}

/* Miller-Rabin; n odd, > 37 */
static bool s185_is_prime(const s185_bn *n)
{
    static const int bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    s185_mont c;
    s185_bn d, onebn;
    uint64_t negone[S185_MAXL], b[S185_MAXL], bm[S185_MAXL], x[S185_MAXL];
    int s = 0, i, j, r, k, nb;
    s185_mont_init(&c, n);
    k = c.k;
    s185_set_u64(&onebn, 1);
    s185_sub(&d, n, &onebn);
    while ((d.d[0] & 1) == 0) { s185_shr1(&d); s++; }
    nb = s185_bits(&d);
    s185_asub(negone, c.m, c.one, k);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < k; j++) b[j] = 0;
        b[0] = (uint64_t)bases[i];
        s185_mmul(bm, b, c.r2, &c);
        for (j = 0; j < k; j++) x[j] = c.one[j];
        for (j = nb - 1; j >= 0; j--) {
            s185_mmul(x, x, x, &c);
            if (s185_bit(&d, j)) s185_mmul(x, x, bm, &c);
        }
        if (s185_eq(x, c.one, k) || s185_eq(x, negone, k)) continue;
        for (r = 1; r < s; r++) {
            s185_mmul(x, x, x, &c);
            if (s185_eq(x, negone, k)) break;
        }
        if (r >= s) return false;
    }
    return true;
}

static void s185_absdiff(uint64_t *r, const uint64_t *a, const uint64_t *b, int k)
{
    if (s185_ge(a, b, k)) s185_asub(r, a, b, k); else s185_asub(r, b, a, k);
}
static void s185_arr_to_bn(s185_bn *t, const uint64_t *a, int k)
{
    int i;
    t->n = k;
    for (i = 0; i < k; i++) t->d[i] = a[i];
    s185_norm(t);
}

/* Pollard-Brent rho; n odd composite. Returns 1 and a nontrivial factor, or 0. */
static int s185_rho(s185_bn *fac, const s185_bn *n)
{
    s185_mont c;
    uint64_t x[S185_MAXL], y[S185_MAXL], ys[S185_MAXL], q[S185_MAXL];
    uint64_t diff[S185_MAXL], cc[S185_MAXL];
    s185_bn g, tb;
    int cst, i, k;
    const long RMAX = 1L << 19;
    s185_mont_init(&c, n);
    k = c.k;
    for (cst = 1; cst <= 3; cst++) {
        long r = 1, kk, lim, it;
        for (i = 0; i < k; i++) { y[i] = 0; cc[i] = 0; q[i] = c.one[i]; }
        y[0] = 2;
        cc[0] = (uint64_t)cst;
        s185_set_u64(&g, 1);
        for (;;) {
            for (i = 0; i < k; i++) x[i] = y[i];
            for (it = 0; it < r; it++) { s185_mmul(y, y, y, &c); s185_addmod(y, y, cc, &c); }
            kk = 0;
            while (kk < r) {
                for (i = 0; i < k; i++) ys[i] = y[i];
                lim = r - kk < 128 ? r - kk : 128;
                for (it = 0; it < lim; it++) {
                    s185_mmul(y, y, y, &c);
                    s185_addmod(y, y, cc, &c);
                    s185_absdiff(diff, x, y, k);
                    s185_mmul(q, q, diff, &c);
                }
                s185_arr_to_bn(&tb, q, k);
                s185_gcd_odd(&g, &tb, n);
                kk += lim;
                if (!s185_is_one(&g)) break;
            }
            if (!s185_is_one(&g)) break;
            if (r >= RMAX) break;
            r <<= 1;
        }
        if (s185_is_one(&g)) return 0;
        if (s185_cmp(&g, n) == 0) {
            do {
                s185_mmul(ys, ys, ys, &c);
                s185_addmod(ys, ys, cc, &c);
                s185_absdiff(diff, x, ys, k);
                s185_arr_to_bn(&tb, diff, k);
                s185_gcd_odd(&g, &tb, n);
            } while (s185_is_one(&g));
        }
        if (s185_cmp(&g, n) != 0) { *fac = g; return 1; }
    }
    return 0;
}

static bool s185_is_semiprime(const s185_bn *v)
{
    s185_bn rem = *v, d, q, rr;
    int cnt = 0, i;
    bool isP;
    if (s185_cmp_u64(v, 4) < 0) return false;
    for (i = 0; i < s185_nsp; i++) {
        uint64_t p = (uint64_t)s185_sp[i];
        if (s185_cmp_u64(&rem, p * p) < 0) break;
        while (s185_mod_small(&rem, p) == 0) {
            s185_div_small(&rem, p);
            cnt++;
            if (cnt > 2) return false;
        }
    }
    if (s185_is_one(&rem)) return cnt == 2;
    if (cnt == 2) return false;
    if (s185_cmp_u64(&rem, (uint64_t)4000000) < 0) return cnt == 1; /* rem prime */
    isP = s185_is_prime(&rem);
    if (cnt == 1) return isP;
    if (isP) return false;
    /* composite, all prime factors >= 2003 */
    if (s185_cmp_u64(&rem, (uint64_t)2003 * 2003 * 2003) < 0) return true;
    if (s185_rho(&d, &rem)) {
        s185_divmod(&q, &rr, &rem, &d);
        return s185_is_prime(&d) && s185_is_prime(&q);
    }
    return true; /* unsplit composite with no small factor: most likely p*q */
}

/* ---------- A102125 in decimal ---------- */
static int s185_rev(uint8_t *out, const uint8_t *in, int len)
{
    int i;
    for (i = 0; i < len; i++) out[i] = in[len - 1 - i];
    while (len > 0 && out[len - 1] == 0) len--;
    return len;
}

static idx_t *s185_found = NULL;
static size_t s185_cnt = 0, s185_cap = 0;
static bool s185_init = false;
static idx_t s185_next = 3;
static uint8_t *s185_x[3];
static int s185_len[3];

seq_t a(idx_t n)
{
    if (!s185_init) {
        int i, j;
        bool comp[2001];
        for (i = 0; i <= 2000; i++) comp[i] = false;
        for (i = 2; i <= 2000; i++) {
            if (comp[i]) continue;
            s185_sp[s185_nsp++] = i;
            for (j = i * i; j <= 2000; j += i) comp[j] = true;
        }
        for (i = 0; i < 3; i++) s185_x[i] = (uint8_t *)malloc(S185_MAXD);
        s185_x[0][0] = 1; s185_len[0] = 1; /* A102125(2) */
        s185_len[1] = 0;                   /* A102125(1) */
        s185_len[2] = 0;                   /* A102125(0) */
        s185_next = 3;
        s185_init = true;
    }
    while (s185_cnt < (size_t)n) {
        uint8_t r[3][S185_MAXD], s[S185_MAXD], v[S185_MAXD];
        int rl[3], L = 0, i, j, vl, carry = 0;
        uint8_t *tmp;
        s185_bn b;
        for (j = 0; j < 3; j++) {
            rl[j] = s185_rev(r[j], s185_x[j], s185_len[j]);
            if (rl[j] > L) L = rl[j];
        }
        for (i = 0; i < L; i++) {
            int t = carry;
            for (j = 0; j < 3; j++) if (i < rl[j]) t += r[j][i];
            s[i] = (uint8_t)(t % 10);
            carry = t / 10;
        }
        while (carry) { s[L++] = (uint8_t)(carry % 10); carry /= 10; }
        vl = s185_rev(v, s, L);
        s185_set_u64(&b, 0);
        for (i = vl - 1; i >= 0; i--) s185_mul_small_add(&b, 10, v[i]);
        if (s185_is_semiprime(&b)) {
            if (s185_cnt == s185_cap) {
                size_t nc = s185_cap ? s185_cap * 2 : 16;
                s185_found = (idx_t *)realloc(s185_found, nc * sizeof(idx_t));
                s185_cap = nc;
            }
            s185_found[s185_cnt++] = s185_next;
        }
        tmp = s185_x[2];
        s185_x[2] = s185_x[1]; s185_len[2] = s185_len[1];
        s185_x[1] = s185_x[0]; s185_len[1] = s185_len[0];
        s185_x[0] = tmp;
        memcpy(s185_x[0], v, (size_t)vl);
        s185_len[0] = vl;
        s185_next++;
    }
    return (seq_t)s185_found[(size_t)(n - 1)];
}
