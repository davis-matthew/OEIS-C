/*
 * A161196  Triangle read by rows generated from A007249, the convolution
 *          square root of A007191.
 * https://oeis.org/A161196
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = A007249(n-k)*A007249(k), 0<=k<=n, read by rows; A007249
 *            has g.f. Product_{m>=1} (1+x^m)^(-12)
 * Range:     i8 n <= 3, i16 n <= 22, i32 n <= 36, i64 n <= 36, i128 n <= 36,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 36 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A007249_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A007249_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static void A007249_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static bool A007249_seq_is_fixed_width(void)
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

static seq_t *a007249_cache = NULL;
static idx_t a007249_len = 0;
static uint64_t *a007249_sig = NULL;

static void a007249_fixed(idx_t need) {
    idx_t N = a007249_len * 2;
    if (N < need) N = need;
    if (a007249_cache != NULL) A007249_release(a007249_cache, a007249_len);
    a007249_cache = A007249_alloc_zero(N);
    a007249_cache[0] = 1;
    for (idx_t m = 1; m < N; m += 2) {
        for (int r = 0; r < 12; r++) {
            for (idx_t i = N - 1; i >= m; i--) {
                a007249_cache[i] -= a007249_cache[i - m];
            }
        }
    }
    a007249_len = N;
}

static void a007249_big(idx_t need) {
    idx_t N = need;
    if (a007249_cache == NULL) {
        a007249_cache = A007249_alloc_zero(N);
        a007249_cache[0] = 1;
        a007249_len = 1;
    } else {
        a007249_cache = A007249_grow_zero(a007249_cache, a007249_len, N);
    }
    free(a007249_sig);
    a007249_sig = (uint64_t *)calloc((size_t)N, sizeof(uint64_t));
    for (idx_t d = 1; d < N; d += 2) {
        for (idx_t j = d; j < N; j += d) a007249_sig[j] += d;
    }
    for (idx_t i = a007249_len; i < N; i++) {
        seq_t s = 0;
        for (idx_t k = 1; k <= i; k++) {
            s += (seq_t)a007249_sig[k] * a007249_cache[i - k];
        }
        a007249_cache[i] = (s * -12) / (seq_t)i;
    }
    a007249_len = N;
}

static seq_t A007249_a(idx_t n) {
    if (n >= a007249_len) {
        if (A007249_seq_is_fixed_width()) a007249_fixed(n + 1);
        else a007249_big(n + 1);
    }
    return a007249_cache[n];
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    return A007249_a(r - k) * A007249_a(k);
}
