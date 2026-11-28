/*
 * A077730  a(n) = A077729(n)^(1/2).
 * https://oeis.org/A077730
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = smallest k such that the decimal digits of k^2 begin with
 *            n copies of n, i.e. sqrt(A077729(n)); found by searching t =
 *            0,1,2,... trailing digits and taking k = ceil(sqrt(P*10^t))
 *            where P = n repeated n times, accepting when k^2 < (P+1)*10^t.
 *            Square roots are computed digit by digit on inte...
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 9, u64 n <= 10, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    int *d;   /* little-endian decimal digits */
    int len;
} A077730_bn;

static void A077730_bn_norm(A077730_bn *a)
{
    while (a->len > 1 && a->d[a->len - 1] == 0)
        a->len--;
}

static void A077730_bn_zero(A077730_bn *a)
{
    a->d[0] = 0;
    a->len = 1;
}

static void A077730_bn_copy(A077730_bn *dst, const A077730_bn *src)
{
    int i;
    for (i = 0; i < src->len; ++i)
        dst->d[i] = src->d[i];
    dst->len = src->len;
}

/* a = a*m + add, for small non-negative m, add */
static void A077730_bn_muladd(A077730_bn *a, int m, int add)
{
    long carry = add;
    int i;
    for (i = 0; i < a->len; ++i) {
        long v = (long)a->d[i] * m + carry;
        a->d[i] = (int)(v % 10);
        carry = v / 10;
    }
    while (carry > 0) {
        a->d[a->len++] = (int)(carry % 10);
        carry /= 10;
    }
    A077730_bn_norm(a);
}

static int A077730_bn_cmp(const A077730_bn *a, const A077730_bn *b)
{
    int i;
    if (a->len != b->len)
        return a->len < b->len ? -1 : 1;
    for (i = a->len - 1; i >= 0; --i)
        if (a->d[i] != b->d[i])
            return a->d[i] < b->d[i] ? -1 : 1;
    return 0;
}

/* a -= b, requires a >= b */
static void A077730_bn_sub(A077730_bn *a, const A077730_bn *b)
{
    int borrow = 0, i;
    for (i = 0; i < a->len; ++i) {
        int v = a->d[i] - borrow - (i < b->len ? b->d[i] : 0);
        if (v < 0) { v += 10; borrow = 1; } else borrow = 0;
        a->d[i] = v;
    }
    A077730_bn_norm(a);
}

/* a += b */
static void A077730_bn_add(A077730_bn *a, const A077730_bn *b)
{
    int carry = 0, i;
    int m = a->len > b->len ? a->len : b->len;
    for (i = 0; i < m; ++i) {
        int v = (i < a->len ? a->d[i] : 0) + (i < b->len ? b->d[i] : 0) + carry;
        a->d[i] = v % 10;
        carry = v / 10;
    }
    a->len = m;
    if (carry)
        a->d[a->len++] = carry;
    A077730_bn_norm(a);
}

/* One step of digit-by-digit square root: bring down group g (0..99). */
static void A077730_sqrt_step(A077730_bn *y, A077730_bn *rem, int g,
                              A077730_bn *tmp)
{
    int dg;
    A077730_bn_muladd(rem, 100, g);
    for (dg = 9; dg >= 0; --dg) {
        A077730_bn_copy(tmp, y);
        A077730_bn_muladd(tmp, 20, dg);
        A077730_bn_muladd(tmp, dg, 0);
        if (A077730_bn_cmp(tmp, rem) <= 0) {
            A077730_bn_sub(rem, tmp);
            A077730_bn_muladd(y, 10, dg);
            return;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;

    /* decimal digits of n */
    int nd[24];
    int nlen = 0;
    {
        idx_t t = n;
        int tmpd[24];
        while (t > 0) { tmpd[nlen++] = (int)(t % 10); t /= 10; }
        for (int i = 0; i < nlen; ++i)
            nd[i] = tmpd[nlen - 1 - i];   /* big-endian */
    }
    long long L = (long long)n * nlen;          /* digits of P */
    int cap = (int)(2 * L + 64);

    int *Pd = (int *)malloc(sizeof(int) * (size_t)(L + 2));
    for (long long i = 0; i < L; ++i)
        Pd[i] = nd[i % nlen];

    A077730_bn y[2], r[2], tmp, lhs, rhs;
    int *pool = (int *)malloc(sizeof(int) * (size_t)cap * 7);
    y[0].d = pool;           r[0].d = pool + cap;
    y[1].d = pool + 2 * cap; r[1].d = pool + 3 * cap;
    tmp.d = pool + 4 * cap;  lhs.d = pool + 5 * cap; rhs.d = pool + 6 * cap;

    /* initialise both parity chains: P*10^0 and P*10^1 */
    for (int p = 0; p < 2; ++p) {
        A077730_bn_zero(&y[p]);
        A077730_bn_zero(&r[p]);
        long long D = L + p;
        long long pos = 0;
        if (D & 1) {
            A077730_sqrt_step(&y[p], &r[p], Pd[0], &tmp);
            pos = 1;
        }
        while (pos < D) {
            int d1 = pos < L ? Pd[pos] : 0;
            int d2 = pos + 1 < L ? Pd[pos + 1] : 0;
            A077730_sqrt_step(&y[p], &r[p], d1 * 10 + d2, &tmp);
            pos += 2;
        }
    }

    A077730_bn *res = NULL;
    for (int t = 0; ; ++t) {
        int s = t & 1;
        if (t >= 2)
            A077730_sqrt_step(&y[s], &r[s], 0, &tmp);
        if (r[s].len == 1 && r[s].d[0] == 0) {
            res = &y[s];               /* exact square */
            break;
        }
        /* k = y+1; need 2y+1 < 10^t + rem */
        A077730_bn_copy(&lhs, &y[s]);
        A077730_bn_muladd(&lhs, 2, 1);
        for (int i = 0; i <= t; ++i)
            rhs.d[i] = 0;
        rhs.d[t] = 1;
        rhs.len = t + 1;
        A077730_bn_add(&rhs, &r[s]);
        if (A077730_bn_cmp(&lhs, &rhs) < 0) {
            A077730_bn_copy(&tmp, &y[s]);
            A077730_bn_muladd(&tmp, 1, 1);
            res = &tmp;
            break;
        }
    }

    seq_t v = 0;
    for (int i = res->len - 1; i >= 0; --i)
        v = v * 10 + res->d[i];

    free(pool);
    free(Pd);
    return v;
}
