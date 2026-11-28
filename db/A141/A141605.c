/*
 * A141605  Triangle read by rows: T(n, k) =
 *          A006722(n)/(A006722(k)*A006722(n-k)).
 * https://oeis.org/A141605
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n, k) = round(A006722(n)/(A006722(k)*A006722(n-k))), read by
 *            rows, * where A006722(m) = (A006722(m-1)*A006722(m-5) +
 *            A006722(m-2)*A006722(m-4) * + A006722(m-3)^2) / A006722(m-6), *
 *            A006722(0) = ... = A006722(5) = 1. * The quotient is not always
 *            an integer; the nearest integer is taken * (all te...
 * Range:     u8 n <= 95, u16 n <= 160, u32 n <= 309, u64 n <= 608,
 *            u128 n <= 1149, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

typedef struct {
    uint32_t *d;
    size_t n; /* used limbs, little-endian, normalized (n == 0 means zero) */
} A141605_bn;

static void A141605_norm(A141605_bn *a)
{
    while (a->n && a->d[a->n - 1] == 0)
        a->n--;
}

static void A141605_free(A141605_bn *a)
{
    free(a->d);
    a->d = NULL;
    a->n = 0;
}

static A141605_bn A141605_from(uint32_t v)
{
    A141605_bn r;
    r.d = (uint32_t *)calloc(1, sizeof(uint32_t));
    r.d[0] = v;
    r.n = 1;
    A141605_norm(&r);
    return r;
}

static A141605_bn A141605_mul(const A141605_bn *a, const A141605_bn *b)
{
    A141605_bn r;
    size_t i, j;
    r.n = a->n + b->n;
    r.d = (uint32_t *)calloc(r.n ? r.n : 1, sizeof(uint32_t));
    for (i = 0; i < a->n; i++) {
        uint64_t carry = 0;
        for (j = 0; j < b->n; j++) {
            uint64_t t = (uint64_t)a->d[i] * b->d[j] + r.d[i + j] + carry;
            r.d[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
        r.d[i + b->n] = (uint32_t)carry;
    }
    A141605_norm(&r);
    return r;
}

static A141605_bn A141605_add(const A141605_bn *a, const A141605_bn *b)
{
    A141605_bn r;
    size_t m = a->n > b->n ? a->n : b->n, i;
    uint64_t carry = 0;
    r.d = (uint32_t *)calloc(m + 1, sizeof(uint32_t));
    for (i = 0; i < m; i++) {
        uint64_t t = (uint64_t)(i < a->n ? a->d[i] : 0) + (i < b->n ? b->d[i] : 0) + carry;
        r.d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    r.d[m] = (uint32_t)carry;
    r.n = m + 1;
    A141605_norm(&r);
    return r;
}

static int A141605_cmp(const A141605_bn *a, const A141605_bn *b)
{
    size_t i;
    if (a->n != b->n)
        return a->n > b->n ? 1 : -1;
    for (i = a->n; i-- > 0;) {
        if (a->d[i] != b->d[i])
            return a->d[i] > b->d[i] ? 1 : -1;
    }
    return 0;
}

/* floor division by shift-and-subtract; den must be nonzero */
static void A141605_divmod(const A141605_bn *num, const A141605_bn *den,
                           A141605_bn *q, A141605_bn *rm)
{
    size_t L = den->n + 1, i, b, bits = num->n * 32;
    uint32_t *r = (uint32_t *)calloc(L, sizeof(uint32_t));
    q->n = num->n;
    q->d = (uint32_t *)calloc(num->n ? num->n : 1, sizeof(uint32_t));
    for (b = bits; b-- > 0;) {
        uint32_t top = 0;
        bool ge = true;
        for (i = 0; i < L; i++) {
            uint32_t nt = r[i] >> 31;
            r[i] = (r[i] << 1) | top;
            top = nt;
        }
        r[0] |= (num->d[b / 32] >> (b % 32)) & 1u;
        for (i = L; i-- > 0;) {
            uint32_t di = i < den->n ? den->d[i] : 0;
            if (r[i] != di) {
                ge = r[i] > di;
                break;
            }
        }
        if (ge) {
            uint32_t borrow = 0;
            for (i = 0; i < L; i++) {
                uint64_t s = (uint64_t)(i < den->n ? den->d[i] : 0) + borrow;
                if ((uint64_t)r[i] < s) {
                    r[i] = (uint32_t)((uint64_t)r[i] + 0x100000000ULL - s);
                    borrow = 1;
                } else {
                    r[i] = (uint32_t)((uint64_t)r[i] - s);
                    borrow = 0;
                }
            }
            q->d[b / 32] |= 1u << (b % 32);
        }
    }
    rm->d = r;
    rm->n = L;
    A141605_norm(q);
    A141605_norm(rm);
}

static A141605_bn *A141605_S = NULL;
static size_t A141605_cnt = 0;
static size_t A141605_cap = 0;

static const A141605_bn *A141605_somos(size_t m)
{
    while (A141605_cnt <= m) {
        size_t i = A141605_cnt;
        A141605_bn v;
        if (A141605_cnt == A141605_cap) {
            size_t nc = A141605_cap ? A141605_cap * 2 : 64;
            A141605_bn *ns = (A141605_bn *)calloc(nc, sizeof(A141605_bn));
            size_t j;
            for (j = 0; j < A141605_cnt; j++)
                ns[j] = A141605_S[j];
            free(A141605_S);
            A141605_S = ns;
            A141605_cap = nc;
        }
        if (i < 6) {
            v = A141605_from(1);
        } else {
            A141605_bn p1 = A141605_mul(&A141605_S[i - 1], &A141605_S[i - 5]);
            A141605_bn p2 = A141605_mul(&A141605_S[i - 2], &A141605_S[i - 4]);
            A141605_bn p3 = A141605_mul(&A141605_S[i - 3], &A141605_S[i - 3]);
            A141605_bn s1 = A141605_add(&p1, &p2);
            A141605_bn s2 = A141605_add(&s1, &p3);
            A141605_bn rm;
            A141605_divmod(&s2, &A141605_S[i - 6], &v, &rm);
            A141605_free(&p1);
            A141605_free(&p2);
            A141605_free(&p3);
            A141605_free(&s1);
            A141605_free(&s2);
            A141605_free(&rm);
        }
        A141605_S[i] = v;
        A141605_cnt++;
    }
    return &A141605_S[m];
}

seq_t a(idx_t n)
{
    idx_t r = 0, k;
    A141605_bn den, q, rm, rm2;
    seq_t res = 0;
    size_t i;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    k = n - r * (r + 1) / 2;
    A141605_somos((size_t)r);
    den = A141605_mul(&A141605_S[k], &A141605_S[r - k]);
    A141605_divmod(&A141605_S[r], &den, &q, &rm);
    rm2 = A141605_add(&rm, &rm);
    if (A141605_cmp(&rm2, &den) > 0) {
        A141605_bn one = A141605_from(1);
        A141605_bn q2 = A141605_add(&q, &one);
        A141605_free(&one);
        A141605_free(&q);
        q = q2;
    }
    for (i = q.n; i-- > 0;) {
        res = (seq_t)(res * 65536u);
        res = (seq_t)(res * 65536u);
        res = (seq_t)(res + q.d[i]);
    }
    A141605_free(&den);
    A141605_free(&q);
    A141605_free(&rm);
    A141605_free(&rm2);
    return res;
}
