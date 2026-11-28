/*
 * A176358  Partial sums of A002503.
 * https://oeis.org/A176358
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{i=1..n} A002503(i); A002503 found by search
 *            (Legendre/Kummer test), then summed
 * Range:     u8 n <= 6, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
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

static void A002503_fill(idx_t n) {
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
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t i;
    A002503_fill(n);
    for (i = 0; i < n; i++) s += (seq_t)A002503_terms[i];
    return s;
}
