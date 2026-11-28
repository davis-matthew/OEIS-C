/*
 * A215925  The number of distinct (up to unitary similarity) *-subalgebras of
 *          the n X n complex matrices.
 * https://oeis.org/A215925
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A006171(k), where A006171 has g.f.
 *            Product_{k>=1} (1 - x^k)^(-tau(k)); a(0) = 1
 * Range:     u8 n <= 8, u16 n <= 20, u32 n <= 57, u64 n <= 169, u128 n <= 525,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A006171_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A006171_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static void A006171_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static bool A006171_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

static seq_t *A006171_F = NULL;
static idx_t A006171_flen = 0;

static void A006171_fixed_build(idx_t size) {
    seq_t *c = A006171_alloc_zero(size);
    idx_t N = size - 1;
    c[0] = 1;
    for (idx_t m = 1; m <= N; m++) {
        for (idx_t i = m; i <= N; i++) {
            seq_t s = c[i];
            for (idx_t k = 1;; k++) {
                idx_t g1 = k * (3 * k - 1) / 2;
                if (m * g1 > i) break;
                seq_t t = c[i - m * g1];
                idx_t g2 = k * (3 * k + 1) / 2;
                if (m * g2 <= i) t += c[i - m * g2];
                if (k & 1) s += t; else s -= t;
            }
            c[i] = s;
        }
    }
    if (A006171_F) A006171_release(A006171_F, A006171_flen);
    A006171_F = c;
    A006171_flen = size;
}

static seq_t *A006171_A = NULL;
static idx_t A006171_acap = 0, A006171_alen = 0;
static seq_t *A006171_B = NULL;
static idx_t A006171_blen = 0;

static void A006171_build_b(idx_t size) {
    uint64_t *tau = (uint64_t *)calloc(size, sizeof(uint64_t));
    uint64_t *bn = (uint64_t *)calloc(size, sizeof(uint64_t));
    for (idx_t d = 1; d < size; d++)
        for (idx_t k = d; k < size; k += d) tau[k]++;
    for (idx_t d = 1; d < size; d++) {
        uint64_t w = (uint64_t)d * tau[d];
        for (idx_t k = d; k < size; k += d) bn[k] += w;
    }
    if (A006171_B) A006171_release(A006171_B, A006171_blen);
    A006171_B = A006171_alloc_zero(size);
    A006171_blen = size;
    for (idx_t k = 1; k < size; k++) A006171_B[k] = (seq_t)bn[k];
    free(tau);
    free(bn);
}

static seq_t A006171_a(idx_t n) {
    if (A006171_is_fixed_width()) {
        if (n >= A006171_flen) {
            idx_t size = A006171_flen + A006171_flen / 2;
            if (size < n + 1) size = n + 1;
            if (size < 64) size = 64;
            A006171_fixed_build(size);
        }
        return A006171_F[n];
    }

    if (n >= A006171_acap) {
        idx_t size = 2 * A006171_acap;
        if (size < n + 1) size = n + 1;
        if (size < 64) size = 64;
        if (A006171_A == NULL) A006171_A = A006171_alloc_zero(size);
        else A006171_A = A006171_grow_zero(A006171_A, A006171_acap, size);
        A006171_acap = size;
        A006171_build_b(size);
    }
    if (A006171_alen == 0) {
        A006171_A[0] = 1;
        A006171_alen = 1;
    }
    for (idx_t i = A006171_alen; i <= n; i++) {
        seq_t s = 0;
        for (idx_t k = 1; k <= i; k++) s += A006171_B[k] * A006171_A[i - k];
        A006171_A[i] = s / (seq_t)i;
        A006171_alen = i + 1;
    }
    return A006171_A[n];
}

seq_t a(idx_t n) {
    seq_t s = A006171_a(n);
    for (idx_t k = 0; k < n; k++) s += A006171_a(k);
    return s;
}
