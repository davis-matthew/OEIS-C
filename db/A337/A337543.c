/*
 * A337543  Primitive terms of A337381: Numbers that are in A337381, but that
 *          have no proper divisor in A337381.
 * https://oeis.org/A337543
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A003973(k) >= 2*sigma(k) and no proper
 *            divisor with that property (search with sieve of blocked
 *            multiples)
 * Range:     u8 n <= 26, u16 n <= 756, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint32_t *A337543_spf = 0;
static unsigned char *A337543_blk = 0;
static uint64_t A337543_limit = 0, A337543_scan = 1;
static uint64_t *A337543_prim = 0;
static uint64_t A337543_cnt = 0, A337543_cap = 0;

static void A337543_grow(void) {
    uint64_t L = A337543_limit ? A337543_limit * 2 : 65536;
    free(A337543_spf);
    free(A337543_blk);
    A337543_spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    A337543_blk = (unsigned char *)calloc((size_t)L + 1, 1);
    for (uint64_t i = 2; i <= L; i++) {
        if (A337543_spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (A337543_spf[j] == 0) A337543_spf[j] = (uint32_t)i;
        }
    }
    for (uint64_t i = 0; i < A337543_cnt; i++) {
        uint64_t p = A337543_prim[i];
        for (uint64_t j = 2 * p; j <= L; j += p) A337543_blk[j] = 1;
    }
    A337543_limit = L;
}

static bool A337543_test(uint64_t k) {
    uint64_t s = 1, t = 1, m = k;
    while (m > 1) {
        uint64_t p = A337543_spf[m];
        uint64_t q = next_prime(p);
        uint64_t ps = 1, pp = 1, qs = 1, qp = 1;
        while (m % p == 0) {
            m /= p;
            pp *= p; ps += pp;
            qp *= q; qs += qp;
        }
        s *= ps;
        t *= qs;
    }
    return t >= 2 * s;
}

seq_t a(idx_t n) {
    while (A337543_cnt < (uint64_t)n) {
        if (A337543_scan >= A337543_limit) A337543_grow();
        uint64_t k = ++A337543_scan;
        if (!A337543_blk[k] && A337543_test(k)) {
            if (A337543_cnt == A337543_cap) {
                A337543_cap = A337543_cap ? A337543_cap * 2 : 1024;
                A337543_prim = (uint64_t *)realloc(A337543_prim, A337543_cap * sizeof(uint64_t));
            }
            A337543_prim[A337543_cnt++] = k;
            for (uint64_t j = 2 * k; j <= A337543_limit; j += k) A337543_blk[j] = 1;
        }
    }
    return (seq_t)A337543_prim[n - 1];
}
