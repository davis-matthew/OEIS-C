/*
 * A065351  Duplicate of A002503.
 * https://oeis.org/A065351
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A002503(n+1); search for k such that (k+1)^2 divides
 *            binomial(2k,k), checked via Legendre/Kummer valuations
 * Range:     i8 n <= 9, i16 n <= 16, i32 n <= 16, i64 n <= 16, i128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A002503_vbin(uint64_t k, uint64_t p) {
    uint64_t v = 0, pw = p;
    for (;;) {
        v += (2 * k) / pw - 2 * (k / pw);
        if (pw > (2 * k) / p) break;
        pw *= p;
    }
    return v;
}

static int A002503_ok(uint64_t k) {
    uint64_t m = k + 1, p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            if (A002503_vbin(k, p) < 2 * e) return 0;
        }
    }
    if (m > 1) {
        if (A002503_vbin(k, m) < 2) return 0;
    }
    return 1;
}

static uint64_t *A002503_terms = NULL;
static idx_t A002503_cnt = 0, A002503_cap = 0;
static uint64_t A002503_next = 1;

static seq_t A002503_a(idx_t n) {
    while (A002503_cnt < n) {
        uint64_t k = A002503_next++;
        if (A002503_ok(k)) {
            if (A002503_cnt == A002503_cap) {
                idx_t nc = A002503_cap ? A002503_cap * 2 : 1024;
                A002503_terms = (uint64_t *)realloc(A002503_terms, nc * sizeof(uint64_t));
                A002503_cap = nc;
            }
            A002503_terms[A002503_cnt++] = k;
        }
    }
    return (seq_t)A002503_terms[n - 1];
}

seq_t a(idx_t n) {
    return A002503_a(n + 1);
}
