/*
 * A384410  Expansion of Product_{k>=1} 1/(1 - k^5 * x)^((1/2)^(k+1)).
 * https://oeis.org/A384410
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: exp(Sum_{k>=1} A000670(5*k) * x^k/k); computed as n*a(n) =
 *            Sum_{k=1..n} A000670(5*k)*a(n-k), a(0) = 1
 * Range:     u8 n <= 0, u16 n <= 1, u32 n <= 2, u64 n <= 3, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A384410_grow(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *r = mem_new(seq_t, newlen);
    idx_t i;
    for (i = 0; i < oldlen; i++) r[i] = old[i];
    if (old) mem_free(old);
    return r;
}

static seq_t A000670_a(idx_t n) {
    static seq_t *A = NULL;
    static seq_t *C = NULL;
    static idx_t len = 0;
    static idx_t cap = 0;

    if (n >= cap) {
        idx_t newcap = cap ? cap : 64;
        while (newcap <= n) newcap *= 2;
        A = A384410_grow(A, cap, newcap);
        C = A384410_grow(C, cap, newcap);
        cap = newcap;
    }

    if (len == 0) {
        A[0] = 1;
        C[0] = 1;
        len = 1;
    }

    while (len <= n) {
        idx_t i = len;
        idx_t k;
        seq_t s = 0;
        C[i] = 0;
        for (k = i; k >= 1; k--) C[k] += C[k - 1];
        for (k = 1; k <= i; k++) s += C[k] * A[i - k];
        A[i] = s;
        len++;
    }

    return A[n];
}

seq_t a(idx_t n) {
    static seq_t *R = NULL;
    static idx_t len = 0;
    static idx_t cap = 0;

    if (n >= cap) {
        idx_t newcap = cap ? cap : 64;
        while (newcap <= n) newcap *= 2;
        R = A384410_grow(R, cap, newcap);
        cap = newcap;
    }

    if (len == 0) {
        R[0] = 1;
        len = 1;
    }

    while (len <= n) {
        idx_t i = len;
        idx_t k;
        seq_t s = 0;
        for (k = 1; k <= i; k++) s += A000670_a(5 * k) * R[i - k];
        R[i] = s / (seq_t)i;
        len++;
    }

    return R[n];
}
