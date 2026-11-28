/*
 * A226030  Smallest m such that A226029(m) = n.
 * https://oeis.org/A226030
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. a(n) = smallest m with A226029(m) = n, where A226029(m)
 *            = A182402(m+1) - A182402(m), the total digits of T(m)+1..T(m+1)
 *            minus those of T(m-1)+1..T(m), T(k) = k(k+1)/2. Candidates m lie
 *            near each k0 = min{m : T(m) >= 10^j}; arithmetic is done in
 *            base-10^9 big integers so no intermediate ov...
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 19, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define A226030_BMAX 160
#define A226030_B 1000000000u

typedef struct { int len; uint32_t d[A226030_BMAX]; } A226030_bn;

static void A226030_norm(A226030_bn *a)
{
    while (a->len > 0 && a->d[a->len - 1] == 0) a->len--;
}

static void A226030_from_u64(A226030_bn *r, uint64_t v)
{
    r->len = 0;
    while (v) { r->d[r->len++] = (uint32_t)(v % A226030_B); v /= A226030_B; }
}

static int A226030_cmp(const A226030_bn *a, const A226030_bn *b)
{
    if (a->len != b->len) return a->len < b->len ? -1 : 1;
    for (int i = a->len - 1; i >= 0; i--)
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}

static void A226030_add(A226030_bn *r, const A226030_bn *a, const A226030_bn *b)
{
    int n = a->len > b->len ? a->len : b->len;
    uint64_t c = 0;
    int i;
    for (i = 0; i < n; i++) {
        uint64_t t = c;
        if (i < a->len) t += a->d[i];
        if (i < b->len) t += b->d[i];
        r->d[i] = (uint32_t)(t % A226030_B);
        c = t / A226030_B;
    }
    if (c && i < A226030_BMAX) r->d[i++] = (uint32_t)c;
    r->len = i;
    A226030_norm(r);
}

/* r = a - b, requires a >= b */
static void A226030_sub(A226030_bn *r, const A226030_bn *a, const A226030_bn *b)
{
    int64_t br = 0;
    for (int i = 0; i < a->len; i++) {
        int64_t t = (int64_t)a->d[i] - br - (i < b->len ? (int64_t)b->d[i] : 0);
        if (t < 0) { t += A226030_B; br = 1; } else br = 0;
        r->d[i] = (uint32_t)t;
    }
    r->len = a->len;
    A226030_norm(r);
}

static void A226030_add_small(A226030_bn *r, uint32_t v)
{
    A226030_bn t;
    A226030_from_u64(&t, v);
    A226030_bn s;
    A226030_add(&s, r, &t);
    *r = s;
}

static void A226030_mul_small(A226030_bn *r, uint32_t v)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < r->len; i++) {
        uint64_t t = (uint64_t)r->d[i] * v + c;
        r->d[i] = (uint32_t)(t % A226030_B);
        c = t / A226030_B;
    }
    while (c && i < A226030_BMAX) { r->d[i++] = (uint32_t)(c % A226030_B); c /= A226030_B; }
    r->len = i;
    A226030_norm(r);
}

static void A226030_mul(A226030_bn *r, const A226030_bn *a, const A226030_bn *b)
{
    int n = a->len + b->len;
    if (n > A226030_BMAX) n = A226030_BMAX;
    for (int i = 0; i < n; i++) r->d[i] = 0;
    for (int i = 0; i < a->len; i++) {
        uint64_t c = 0;
        int j;
        for (j = 0; j < b->len && i + j < n; j++) {
            uint64_t t = (uint64_t)r->d[i + j] + (uint64_t)a->d[i] * b->d[j] + c;
            r->d[i + j] = (uint32_t)(t % A226030_B);
            c = t / A226030_B;
        }
        int k = i + j;
        while (c && k < n) {
            uint64_t t = (uint64_t)r->d[k] + c;
            r->d[k] = (uint32_t)(t % A226030_B);
            c = t / A226030_B;
            k++;
        }
    }
    r->len = n;
    A226030_norm(r);
}

static void A226030_half(A226030_bn *r)
{
    uint64_t rem = 0;
    for (int i = r->len - 1; i >= 0; i--) {
        uint64_t cur = rem * A226030_B + r->d[i];
        r->d[i] = (uint32_t)(cur / 2);
        rem = cur % 2;
    }
    A226030_norm(r);
}

static void A226030_pow10(A226030_bn *r, int k)
{
    int q = k / 9, s = k % 9;
    uint32_t v = 1;
    for (int i = 0; i < s; i++) v *= 10;
    r->len = q + 1;
    for (int i = 0; i < q; i++) r->d[i] = 0;
    r->d[q] = v;
}

static int A226030_digits(const A226030_bn *a)
{
    if (a->len == 0) return 0;
    int d = (a->len - 1) * 9;
    uint32_t t = a->d[a->len - 1];
    while (t) { d++; t /= 10; }
    return d;
}

/* r = m(m+1)/2 */
static void A226030_T(A226030_bn *r, const A226030_bn *m)
{
    A226030_bn m1 = *m;
    A226030_add_small(&m1, 1);
    A226030_mul(r, m, &m1);
    A226030_half(r);
}

/* total digits of the integers lo+1..hi (lo < hi) */
static void A226030_D(A226030_bn *r, const A226030_bn *lo, const A226030_bn *hi)
{
    int dl = A226030_digits(lo), dh = A226030_digits(hi);
    A226030_bn diff;
    A226030_sub(&diff, hi, lo);
    *r = diff;
    A226030_mul_small(r, (uint32_t)dl);
    A226030_bn h1 = *hi;
    A226030_add_small(&h1, 1);
    for (int k = dl + 1; k <= dh; k++) {
        A226030_bn p, t, s;
        A226030_pow10(&p, k - 1);
        A226030_sub(&t, &h1, &p);
        A226030_add(&s, r, &t);
        *r = s;
    }
}

/* A226029(m), m >= 1; returns false if it is negative (never expected) */
static bool A226030_f(A226030_bn *r, const A226030_bn *m)
{
    A226030_bn mm1, mp1, t0, t1, t2, d0, d1;
    mm1 = *m;
    {
        A226030_bn one;
        A226030_from_u64(&one, 1);
        A226030_sub(&mm1, m, &one);
    }
    mp1 = *m;
    A226030_add_small(&mp1, 1);
    A226030_T(&t0, &mm1);
    A226030_T(&t1, m);
    A226030_T(&t2, &mp1);
    A226030_D(&d0, &t0, &t1);
    A226030_D(&d1, &t1, &t2);
    if (A226030_cmp(&d1, &d0) < 0) return false;
    A226030_sub(r, &d1, &d0);
    return true;
}

/* smallest m with T(m) >= 10^j */
static void A226030_k0(A226030_bn *res, int j)
{
    A226030_bn P, m, cand, t, step;
    A226030_pow10(&P, j);
    m.len = 0;
    int ndig = j / 2 + 2;
    for (int pos = ndig - 1; pos >= 0; pos--) {
        for (uint32_t dg = 9; dg >= 1; dg--) {
            A226030_pow10(&step, pos);
            A226030_mul_small(&step, dg);
            A226030_add(&cand, &m, &step);
            A226030_T(&t, &cand);
            if (A226030_cmp(&t, &P) < 0) { m = cand; break; }
        }
    }
    A226030_add_small(&m, 1);
    *res = m;
}

seq_t a(idx_t n)
{
    A226030_bn target, best, fv;
    A226030_from_u64(&target, (uint64_t)n);
    bool found = false;
    best.len = 0;
    for (idx_t j = 0; j <= n + 3; j++) {
        if ((long long)j + 30 > 9LL * (A226030_BMAX / 2)) break;
        A226030_bn k0, lo, hi, ten;
        A226030_k0(&k0, (int)j);
        A226030_from_u64(&ten, 10);
        if (A226030_cmp(&k0, &ten) > 0 && !(k0.len == 1 && k0.d[0] <= 11))
            A226030_sub(&lo, &k0, &ten);
        else
            A226030_from_u64(&lo, 1);
        A226030_add(&hi, &k0, &ten);
        if (found && A226030_cmp(&lo, &best) >= 0) break;
        A226030_bn m = lo;
        while (A226030_cmp(&m, &hi) <= 0) {
            if (found && A226030_cmp(&m, &best) >= 0) break;
            if (A226030_f(&fv, &m) && A226030_cmp(&fv, &target) == 0) {
                best = m;
                found = true;
                break;
            }
            A226030_add_small(&m, 1);
        }
    }
    seq_t r = 0;
    if (!found) return r;
    for (int i = best.len - 1; i >= 0; i--) {
        r = r * (seq_t)A226030_B + (seq_t)best.d[i];
    }
    return r;
}
