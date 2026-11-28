/*
 * A119528  Determinant of n X n matrix of first n^2 number of trees with n
 *          unlabeled nodes (A000055).
 * https://oeis.org/A119528
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = det(M_n), where M_n is the n X n matrix whose row-major
 *            entries are A000055(0..n^2-1) (number of trees with k unlabeled
 *            nodes, A000055(0)=1). A000055(k) = r(k) - Sum_{1<=i<=j, i+j=k}
 *            r(i)*r(j) + [k even]*binomial(r(k/2)+1,2), r = A000081: r(1)=1,
 *            r(m+1) = (1/m)*Sum_{k=1..m} s(k)*r(m+1-k),...
 * Range:     i8 n <= 3, i16 n <= 4, i32 n <= 4, i64 n <= 5, i128 n <= 6,
 *            big any n
 * Validated: full, pass, 17 terms through n = 17 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static int A119528_width_bits(void)
{
    seq_t x = 1;
    int w = 0;
    do {
        x = (seq_t)(x * 2u);
        w++;
    } while (x != 0 && w < 300);
    return w;
}

#define A119528_BL 16
typedef struct { uint32_t v[A119528_BL]; } A119528_bn;

static void A119528_zero(A119528_bn *a) { memset(a->v, 0, sizeof a->v); }
static void A119528_set(A119528_bn *a, uint32_t x) { A119528_zero(a); a->v[0] = x; }

static void A119528_add(A119528_bn *a, const A119528_bn *b)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < A119528_BL; i++) {
        c += (uint64_t)a->v[i] + b->v[i];
        a->v[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void A119528_sub(A119528_bn *a, const A119528_bn *b)
{
    uint64_t br = 0;
    int i;
    for (i = 0; i < A119528_BL; i++) {
        uint64_t t = (uint64_t)a->v[i] - b->v[i] - br;
        a->v[i] = (uint32_t)t;
        br = (t >> 63) & 1;
    }
}

static void A119528_mul(A119528_bn *c, const A119528_bn *a, const A119528_bn *b)
{
    A119528_bn r;
    int i, j;
    A119528_zero(&r);
    for (i = 0; i < A119528_BL; i++) {
        uint64_t carry = 0;
        if (a->v[i] == 0) continue;
        for (j = 0; i + j < A119528_BL; j++) {
            uint64_t t = (uint64_t)a->v[i] * b->v[j] + r.v[i + j] + carry;
            r.v[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
    }
    *c = r;
}

static void A119528_muls(A119528_bn *a, uint32_t m)
{
    uint64_t carry = 0;
    int i;
    for (i = 0; i < A119528_BL; i++) {
        uint64_t t = (uint64_t)a->v[i] * m + carry;
        a->v[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void A119528_divs(A119528_bn *a, uint32_t d)
{
    uint64_t rem = 0;
    int i;
    for (i = A119528_BL - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a->v[i];
        a->v[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static seq_t A119528_to_seq(const A119528_bn *a)
{
    seq_t res = 0;
    int i, b;
    for (i = A119528_BL - 1; i >= 0; i--)
        for (b = 3; b >= 0; b--)
            res = (seq_t)(res * 256u + (unsigned)((a->v[i] >> (8 * b)) & 255u));
    return res;
}

/* fill t[0..cnt-1] with A000055(0..cnt-1) */
static void A119528_terms(size_t cnt, seq_t *t)
{
    int w = A119528_width_bits();
    size_t i, m, k, d;
    t[0] = 1;
    if (w >= 300) {
        size_t L = cnt;
        seq_t *R = mem_new(seq_t, L + 2);
        seq_t *S = mem_new(seq_t, L + 2);
        R[1] = 1; S[1] = 1;
        for (m = 1; m + 1 <= L; m++) {
            seq_t acc = 0, sm = 0;
            for (k = 1; k <= m; k++) acc += S[k] * R[m + 1 - k];
            acc /= (seq_t)m;
            R[m + 1] = acc;
            k = m + 1;
            for (d = 1; d <= k; d++)
                if (k % d == 0) sm += R[d] * (seq_t)d;
            S[m + 1] = sm;
        }
        for (i = 1; i < cnt; i++) {
            seq_t res = R[i];
            size_t j;
            if (i % 2 == 0) {
                seq_t h = R[i / 2];
                res += h * (h + 1) / 2;
            }
            for (j = 1; 2 * j <= i; j++) res -= R[j] * R[i - j];
            t[i] = res;
        }
        mem_free(R);
        mem_free(S);
        return;
    }
    {
        size_t L = cnt - 1;
        A119528_bn *r, *s;
        A119528_bn acc, tmp, h;
        if (L > (size_t)(w + 30)) L = (size_t)(w + 30);
        r = (A119528_bn *)malloc((L + 3) * sizeof(A119528_bn));
        s = (A119528_bn *)malloc((L + 3) * sizeof(A119528_bn));
        A119528_zero(&r[0]); A119528_zero(&s[0]);
        A119528_set(&r[1], 1); A119528_set(&s[1], 1);
        for (m = 1; m < L; m++) {
            A119528_zero(&acc);
            for (k = 1; k <= m; k++) {
                A119528_mul(&tmp, &s[k], &r[m + 1 - k]);
                A119528_add(&acc, &tmp);
            }
            A119528_divs(&acc, (uint32_t)m);
            r[m + 1] = acc;
            A119528_zero(&s[m + 1]);
            for (d = 1; d <= m + 1; d++)
                if ((m + 1) % d == 0) {
                    tmp = r[d];
                    A119528_muls(&tmp, (uint32_t)d);
                    A119528_add(&s[m + 1], &tmp);
                }
        }
        for (i = 1; i < cnt; i++) {
            if (i > L) { t[i] = 0; continue; }
            acc = r[i];
            for (k = 1; 2 * k <= i; k++) {
                A119528_mul(&tmp, &r[k], &r[i - k]);
                A119528_sub(&acc, &tmp);
            }
            if (i % 2 == 0) {
                A119528_bn one;
                h = r[i / 2];
                A119528_set(&one, 1);
                tmp = h;
                A119528_add(&tmp, &one);
                A119528_mul(&tmp, &tmp, &h);
                A119528_divs(&tmp, 2);
                A119528_add(&acc, &tmp);
            }
            t[i] = A119528_to_seq(&acc);
        }
        free(r);
        free(s);
    }
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n, i, j, k;
    size_t cnt = N * N;
    seq_t *M = mem_new(seq_t, cnt + 1);
    seq_t prev = 1, res;
    int sign = 1;
    A119528_terms(cnt, M);
    for (k = 0; k + 1 < N; k++) {
        if (M[k * N + k] == 0) {
            size_t p = k + 1;
            while (p < N && M[p * N + k] == 0) p++;
            if (p == N) { mem_free(M); return 0; }
            for (j = 0; j < N; j++) {
                seq_t tmp = M[k * N + j];
                M[k * N + j] = M[p * N + j];
                M[p * N + j] = tmp;
            }
            sign = -sign;
        }
        for (i = k + 1; i < N; i++)
            for (j = k + 1; j < N; j++)
                M[i * N + j] = (M[i * N + j] * M[k * N + k] - M[i * N + k] * M[k * N + j]) / prev;
        prev = M[k * N + k];
    }
    res = M[(N - 1) * N + (N - 1)];
    if (sign < 0) res = -res;
    mem_free(M);
    return res;
}
