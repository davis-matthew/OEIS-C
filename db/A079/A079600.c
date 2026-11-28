/*
 * A079600  a(n) = A000670(p-1)/p with p = prime(n+1).
 * https://oeis.org/A079600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000670(p-1)/p with p = prime(n+1); A000670(m) =
 *            Sum_{k=1..m} binomial(m,k)*A000670(m-k), A000670(0) = 1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 7, u128 n <= 10,
 *            big any n
 * Validated: full, pass, 81 terms through n = 81 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A000670_grow(seq_t *old, idx_t oldlen, idx_t newlen) {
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
        idx_t j;
        while (newcap <= n) newcap *= 2;
        A = A000670_grow(A, cap, newcap);
        C = A000670_grow(C, cap, newcap);
        for (j = cap; j < newcap; j++) {
            A[j] = 0;
            C[j] = 0;
        }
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

static uint64_t A079600_prime(idx_t m) {
    /* m-th prime, 1-indexed, by trial division */
    uint64_t c = 1;
    idx_t cnt = 0;
    while (cnt < m) {
        uint64_t d;
        int ok;
        c++;
        ok = 1;
        for (d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = 0; break; }
        }
        if (ok) cnt++;
    }
    return c;
}

seq_t a(idx_t n) {
    uint64_t p = A079600_prime(n + 1);
    return A000670_a((idx_t)(p - 1)) / (seq_t)p;
}
