/*
 * A335955  a(n) = (4^n*(Z(-n, 1/4) - Z(-n, 3/4)) + Z(-n,
 *          1)*(2^(n+1)-1))*A171977(n+1), where Z(n, c) is the Hurwitz zeta
 *          function.
 * https://oeis.org/A335955
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   A002425 interleaved with A028296 with signs: a(0)=0;
 *            a(2m)=A028296(m) for m>=1 (Euler numbers E_{2m});
 *            a(2k-1)=(-1)^k*A002425(k) (odd part of tangent number T_k)
 * Range:     i8 n <= 7, i16 n <= 9, i32 n <= 15, i64 n <= 23, i128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

/* ---- A002425 ---- */
static size_t A002425_limbs(idx_t j) {
    uint64_t m = 2 * (uint64_t)j, lg = 1;
    while (((uint64_t)1 << lg) < m) lg++;
    return (size_t)((m * lg + 64) / 32 + 1);
}

static int A002425_width(void) {
    seq_t x = 1;
    int w = 0;
    while (x != 0 && w < 300) { x = (seq_t)(x * 2); w++; }
    return w;
}

static uint32_t *A002425_data = 0;
static size_t *A002425_off = 0;
static size_t *A002425_len = 0;
static idx_t A002425_cap = 0;

static void A002425_build(idx_t N) {
    idx_t j, k;
    size_t i, total = 0;
    free(A002425_data); free(A002425_off); free(A002425_len);
    A002425_off = (size_t *)malloc((size_t)(N + 1) * sizeof(size_t));
    A002425_len = (size_t *)malloc((size_t)(N + 1) * sizeof(size_t));
    A002425_off[0] = 0; A002425_len[0] = 0;
    for (j = 1; j <= N; j++) {
        A002425_off[j] = total;
        A002425_len[j] = A002425_limbs(j);
        total += A002425_len[j];
    }
    A002425_data = (uint32_t *)calloc(total, sizeof(uint32_t));
    A002425_data[A002425_off[1]] = 1;
    for (k = 2; k <= N; k++) {
        uint32_t *p = A002425_data + A002425_off[k];
        const uint32_t *q = A002425_data + A002425_off[k - 1];
        uint64_t carry = 0;
        for (i = 0; i < A002425_len[k]; i++) {
            uint64_t x = carry;
            if (i < A002425_len[k - 1]) x += (uint64_t)(k - 1) * q[i];
            p[i] = (uint32_t)x;
            carry = x >> 32;
        }
    }
    for (k = 2; k <= N; k++) {
        for (j = k; j <= N; j++) {
            uint32_t *p = A002425_data + A002425_off[j];
            const uint32_t *q = A002425_data + A002425_off[j - 1];
            uint64_t c1 = (uint64_t)(j - k), c2 = (uint64_t)(j - k + 2);
            size_t lq = A002425_len[j - 1];
            uint64_t carry = 0;
            for (i = 0; i < A002425_len[j]; i++) {
                uint64_t x = c2 * p[i] + carry;
                if (i < lq) x += c1 * q[i];
                p[i] = (uint32_t)x;
                carry = x >> 32;
            }
        }
    }
    A002425_cap = N;
}

static seq_t A002425_a(idx_t n) {
    int W = A002425_width();
    idx_t v, t, N;
    const uint32_t *p;
    size_t len;
    seq_t r = 0;

    if (n == 0) return 0;
    if (W < 300 && n > 300) return 0;

    if (n > A002425_cap) {
        N = n;
        if (N < 2 * A002425_cap) N = 2 * A002425_cap;
        if (N < 32) N = 32;
        A002425_build(N);
    }

    v = 0; t = n;
    while ((t & 1) == 0) { v++; t >>= 1; }
    v = 2 * n - 2 - v;

    p = A002425_data + A002425_off[n];
    len = A002425_len[n];

    if (W < 300) {
        idx_t b = v + (idx_t)W;
        while (b > v) {
            idx_t bit;
            b--;
            bit = ((size_t)(b / 32) < len) ? ((p[b / 32] >> (b % 32)) & 1u) : 0;
            r = (seq_t)((r << 1) | (seq_t)bit);
        }
        return r;
    } else {
        size_t top = len;
        while (top > 0 && p[top - 1] == 0) top--;
        while (top > 0) {
            top--;
            r = (r << 32) | (seq_t)p[top];
        }
        return r >> v;
    }
}

/* ---- A028296 ---- */
static seq_t *A028296_A = NULL;
static size_t A028296_cap = 0;
static idx_t A028296_max = 0;

static seq_t A028296_a(idx_t n)
{
    if (A028296_A == NULL) {
        A028296_cap = 8;
        A028296_A = mem_new(seq_t, A028296_cap);
        for (size_t i = 0; i < A028296_cap; ++i) A028296_A[i] = 0;
        A028296_A[0] = 1;
        A028296_max = 0;
    }
    if ((size_t)n >= A028296_cap) {
        size_t new_cap = A028296_cap;
        while (new_cap <= (size_t)n) new_cap <<= 1;
        seq_t *tmp = mem_resize(seq_t, A028296_A, new_cap);
        if (tmp == NULL) return 0;
        A028296_A = tmp;
        A028296_cap = new_cap;
    }
    for (idx_t k = A028296_max + 1; k <= n; ++k) {
        seq_t sum = 0;
        seq_t binom = 1;
        for (idx_t i = 0; i < k; ++i) {
            sum += A028296_A[i] * binom;
            if (i < k - 1) {
                seq_t aik = ((seq_t)k) * 2 - ((seq_t)i) * 2;
                seq_t num = aik * (aik - 1);
                seq_t den = ((seq_t)i * 2 + 2) * ((seq_t)i * 2 + 1);
                binom = (binom * num) / den;
            }
        }
        A028296_A[k] = -sum;
        A028296_max = k;
    }
    return A028296_A[n];
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if ((n & 1) == 0) return A028296_a(n / 2);
    idx_t k = (n + 1) / 2;
    seq_t v = A002425_a(k);
    if (k & 1) return -v;
    return v;
}
