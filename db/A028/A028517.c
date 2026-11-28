/*
 * A028517  Expansion of A007245^24.
 * https://oeis.org/A028517
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] A(x)^24 with A(x) = E_4(x)/f(-x)^8 = g.f. of
 *            A007245. A007245 via p8 (n*p8(n) = 8*Sum_{k=1..n}
 *            sigma(k)*p8(n-k), p8(0) = 1) and A(n) = Sum_{k=0..n}
 *            e(k)*p8(n-k), e(0) = 1, e(k) = 240*sigma_3(k). Power by J.C.P.
 *            Miller recurrence: a(0) = 1, a(n) = (1/n) * Sum_{k=1..n} (25*k -
 *            n) * A(k...
 * Range:     u8 n <= 0, u16 n <= 1, u32 n <= 2, u64 n <= 5, u128 n <= 13,
 *            big any n
 * Validated: full, pass, 4001 terms through n = 4000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static bool A028517_fixed(void) {
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0) return true;
    }
    return false;
}

static uint64_t *A028517_S1 = NULL, *A028517_S3 = NULL;
static idx_t A028517_slen = 0;

static void A028517_sigma(idx_t len) {
    idx_t d, m;
    if (len <= A028517_slen) return;
    free(A028517_S1);
    free(A028517_S3);
    A028517_S1 = (uint64_t *)calloc((size_t)len, sizeof(uint64_t));
    A028517_S3 = (uint64_t *)calloc((size_t)len, sizeof(uint64_t));
    for (d = 1; d < len; d++)
        for (m = d; m < len; m += d) {
            A028517_S1[m] += d;
            A028517_S3[m] += (uint64_t)d * d * d;
        }
    A028517_slen = len;
}

static seq_t *A028517_grow(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    idx_t i;
    for (i = 0; i < newlen; i++) p[i] = 0;
    for (i = 0; i < oldlen; i++) p[i] = old[i];
    if (old != NULL) mem_free(old);
    return p;
}

/* ---------- arbitrary-precision path: incremental, exact divisions ---------- */
static seq_t *A028517_P = NULL, *A028517_A = NULL, *A028517_B = NULL;
static idx_t A028517_len = 0;

static void A028517_ensure_big(idx_t len) {
    idx_t m, k;
    if (len <= A028517_len) return;
    A028517_sigma(len);
    A028517_P = A028517_grow(A028517_P, A028517_len, len);
    A028517_A = A028517_grow(A028517_A, A028517_len, len);
    A028517_B = A028517_grow(A028517_B, A028517_len, len);
    for (m = A028517_len; m < len; m++) {
        if (m == 0) {
            A028517_P[0] = 1;
            A028517_A[0] = 1;
            A028517_B[0] = 1;
            continue;
        }
        {
            seq_t s = 0;
            for (k = 1; k <= m; k++)
                s += A028517_P[m - k] * (seq_t)A028517_S1[k];
            A028517_P[m] = s * 8 / (seq_t)m;
        }
        {
            seq_t r = A028517_P[m];
            for (k = 1; k <= m; k++)
                r += A028517_P[m - k] * ((seq_t)240 * (seq_t)A028517_S3[k]);
            A028517_A[m] = r;
        }
        {
            seq_t pos = 0, tot = 0;
            for (k = 1; k <= m; k++) {
                seq_t t = A028517_A[k] * A028517_B[m - k];
                tot += t;
                pos += t * (seq_t)(25 * (uint64_t)k);
            }
            A028517_B[m] = (pos - tot * (seq_t)m) / (seq_t)m;
        }
    }
    A028517_len = len;
}

/* ---------- fixed-width path: division-free (wraparound-safe) ---------- */
static seq_t *A028517_FB = NULL;
static idx_t A028517_flen = 0;

static seq_t *A028517_mul(const seq_t *X, const seq_t *Y, idx_t L) {
    seq_t *C = mem_new(seq_t, (size_t)L);
    idx_t i, j;
    for (i = 0; i < L; i++) {
        seq_t s = 0;
        for (j = 0; j <= i; j++) s += X[j] * Y[i - j];
        C[i] = s;
    }
    return C;
}

static void A028517_build_fixed(idx_t L) {
    idx_t m, k, i;
    int r;
    seq_t *P = mem_new(seq_t, (size_t)L);
    seq_t *A, *A2, *A3, *A6, *A12, *A24;
    A028517_sigma(L);
    for (i = 0; i < L; i++) P[i] = 0;
    P[0] = 1;
    for (r = 0; r < 8; r++)
        for (k = 1; k < L; k++)
            for (i = k; i < L; i++) P[i] += P[i - k];
    A = mem_new(seq_t, (size_t)L);
    for (m = 0; m < L; m++) {
        seq_t s = P[m];
        for (k = 1; k <= m; k++)
            s += P[m - k] * ((seq_t)240 * (seq_t)A028517_S3[k]);
        A[m] = s;
    }
    A2 = A028517_mul(A, A, L);
    A3 = A028517_mul(A2, A, L);
    A6 = A028517_mul(A3, A3, L);
    A12 = A028517_mul(A6, A6, L);
    A24 = A028517_mul(A12, A12, L);
    mem_free(P); mem_free(A); mem_free(A2); mem_free(A3); mem_free(A6); mem_free(A12);
    if (A028517_FB != NULL) mem_free(A028517_FB);
    A028517_FB = A24;
    A028517_flen = L;
}

seq_t a(idx_t n) {
    if (A028517_fixed()) {
        if (n >= A028517_flen) {
            idx_t L = A028517_flen + A028517_flen / 2;
            if (L < n + 1) L = n + 1;
            if (L < 16) L = 16;
            A028517_build_fixed(L);
        }
        return A028517_FB[n];
    }
    A028517_ensure_big(n + 1);
    return A028517_B[n];
}
