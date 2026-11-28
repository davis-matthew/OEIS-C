/*
 * A028516  Expansion of A007245^8.
 * https://oeis.org/A028516
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = A(x)^8 with A(x) = E_4(x)/f(-x)^8 (A007245), so G.f. =
 *            E_4(x)^8 * Product_{k>=1} 1/(1-x^k)^64. a(n) = Sum_{k=0..n}
 *            q(k)*p(n-k), where p(n): n*p(n) = 64*Sum_{k=1..n}
 *            sigma(k)*p(n-k), p(0) = 1; q = coefficients of E_4^8, E_4 = 1 +
 *            Sum_{k>=1} 240*sigma_3(k)*x^k: n*q(n) = Sum_{k=1..n} (9k-n)*e...
 * Range:     u8 n <= 0, u16 n <= 1, u32 n <= 3, u64 n <= 7, u128 n <= 22,
 *            big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static bool A028516_fixed(void) {
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0) return true;
    }
    return false;
}

static uint64_t *A028516_S1 = NULL, *A028516_S3 = NULL;

static void A028516_sigma(idx_t len) {
    idx_t d, m;
    free(A028516_S1);
    free(A028516_S3);
    A028516_S1 = (uint64_t *)calloc((size_t)len, sizeof(uint64_t));
    A028516_S3 = (uint64_t *)calloc((size_t)len, sizeof(uint64_t));
    for (d = 1; d < len; d++)
        for (m = d; m < len; m += d) {
            A028516_S1[m] += d;
            A028516_S3[m] += (uint64_t)d * d * d;
        }
}

static seq_t *A028516_grow(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    idx_t i;
    for (i = 0; i < newlen; i++) p[i] = 0;
    if (old != NULL) {
        for (i = 0; i < oldlen; i++) p[i] = old[i];
        mem_free(old);
    }
    return p;
}

static seq_t *A028516_P = NULL, *A028516_Q = NULL, *A028516_G = NULL;
static idx_t A028516_len = 0;

static seq_t *A028516_mul(const seq_t *x, const seq_t *y, idx_t len) {
    seq_t *r = mem_new(seq_t, (size_t)len);
    idx_t i, j;
    for (i = 0; i < len; i++) {
        seq_t s = 0;
        for (j = 0; j <= i; j++) s += x[j] * y[i - j];
        r[i] = s;
    }
    return r;
}

static void A028516_build_fixed(idx_t len) {
    idx_t k, i;
    int r;
    seq_t *P = A028516_grow(NULL, 0, len);
    seq_t *E = A028516_grow(NULL, 0, len);
    seq_t *A, *B, *C, *D;
    A028516_sigma(len);
    P[0] = 1;
    for (r = 0; r < 8; r++)
        for (k = 1; k < len; k++)
            for (i = k; i < len; i++)
                P[i] += P[i - k];
    E[0] = 1;
    for (k = 1; k < len; k++) E[k] = (seq_t)A028516_S3[k] * 240;
    A = A028516_mul(E, P, len);
    mem_free(E);
    mem_free(P);
    B = A028516_mul(A, A, len);
    mem_free(A);
    C = A028516_mul(B, B, len);
    mem_free(B);
    D = A028516_mul(C, C, len);
    mem_free(C);
    if (A028516_G != NULL) mem_free(A028516_G);
    A028516_G = D;
    A028516_len = len;
}

static void A028516_build_big(idx_t len) {
    idx_t m, k, old = A028516_len;
    A028516_sigma(len);
    A028516_P = A028516_grow(A028516_P, old, len);
    A028516_Q = A028516_grow(A028516_Q, old, len);
    for (m = old; m < len; m++) {
        if (m == 0) {
            A028516_P[0] = 1;
            A028516_Q[0] = 1;
            continue;
        }
        {
            seq_t s = 0;
            for (k = 1; k <= m; k++)
                s += A028516_P[m - k] * (seq_t)A028516_S1[k];
            A028516_P[m] = s * 64 / m;
        }
        {
            seq_t pos = 0, neg = 0;
            for (k = 1; k <= m; k++) {
                long long c = 9LL * (long long)k - (long long)m;
                seq_t e = (seq_t)A028516_S3[k] * 240;
                if (c > 0)
                    pos += A028516_Q[m - k] * e * (seq_t)c;
                else if (c < 0)
                    neg += A028516_Q[m - k] * e * (seq_t)(-c);
            }
            A028516_Q[m] = (pos - neg) / m;
        }
    }
    A028516_len = len;
}

seq_t a(idx_t n) {
    if (A028516_fixed()) {
        if (n >= A028516_len) {
            idx_t L = n + 1;
            if (L < 2 * A028516_len) L = 2 * A028516_len;
            if (L < 16) L = 16;
            A028516_build_fixed(L);
        }
        return A028516_G[n];
    } else {
        idx_t k;
        seq_t r = 0;
        if (n >= A028516_len) {
            idx_t L = n + 1;
            if (L < A028516_len + A028516_len / 4) L = A028516_len + A028516_len / 4;
            if (L < 16) L = 16;
            A028516_build_big(L);
        }
        for (k = 0; k <= n; k++)
            r += A028516_Q[k] * A028516_P[n - k];
        return r;
    }
}
