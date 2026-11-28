/*
 * A326182  Numbers for which A003961(n) <= A064989(sigma(A003961(n))).
 * https://oeis.org/A326182
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A003961(k) <= A064989(sigma(A003961(k)));
 *            search: perfect squares k^2 merged with nonsquares of the form
 *            360000*q (q prime or 81*prime)
 * Range:     u8 n <= 6, u16 n <= 66, u32 n <= 4011, u64 n <= 4011,
 *            u128 n <= 4011, big any n
 * Validated: full, pass, 4011 terms through n = 4011 (2026-11-26)
 * Helpers:   factor_u64, is_prime_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"
#include "../utils/next_prime.h"
#include "../utils/factor_u64.h"

typedef unsigned __int128 A326182_u128;

static uint64_t A326182_prev_prime(uint64_t p) {
    uint64_t q = p - 1;
    while (q > 2 && !is_prime_u64(q)) --q;
    return q;
}

static bool A326182_test(uint64_t n) {
    uint64_t pr[64], ex[64];
    size_t cnt = 0, i;
    factor_u64(n, pr, ex, &cnt);
    uint64_t s = 1;
    for (i = 0; i < cnt; i++) {
        uint64_t q = next_prime(pr[i]);
        for (uint64_t e = 0; e < ex[i]; e++) s *= q;
    }
    cnt = 0;
    factor_u64(s, pr, ex, &cnt);
    A326182_u128 sg = 1;
    for (i = 0; i < cnt; i++) {
        A326182_u128 term = 1, pw = 1;
        for (uint64_t e = 0; e < ex[i]; e++) {
            pw *= pr[i];
            term += pw;
        }
        sg *= term;
    }
    uint64_t m = (uint64_t)sg;
    cnt = 0;
    factor_u64(m, pr, ex, &cnt);
    A326182_u128 r = 1;
    for (i = 0; i < cnt; i++) {
        if (pr[i] == 2) continue;
        uint64_t q = A326182_prev_prime(pr[i]);
        for (uint64_t e = 0; e < ex[i]; e++) r *= q;
    }
    return (A326182_u128)s <= r;
}

static uint64_t *A326182_terms = 0;
static size_t A326182_cnt = 0, A326182_cap = 0;
static uint64_t A326182_k = 0;      /* last square root tried */
static uint64_t A326182_q = 1;      /* last nonsquare q tried */
static uint64_t A326182_sq_pend = 0;
static uint64_t A326182_ns_pend = 0;

static void A326182_next_sq(void) {
    while (A326182_sq_pend == 0) {
        uint64_t k = ++A326182_k;
        if (A326182_test(k * k)) A326182_sq_pend = k * k;
    }
}

static void A326182_next_ns(void) {
    while (A326182_ns_pend == 0) {
        uint64_t q = ++A326182_q;
        bool ok = false;
        if (is_prime_u64(q)) ok = true;
        else if (q % 81 == 0 && q / 81 >= 7 && is_prime_u64(q / 81)) ok = true;
        if (ok && A326182_test(360000ULL * q)) A326182_ns_pend = 360000ULL * q;
    }
}

seq_t a(idx_t n) {
    while (A326182_cnt < (size_t)n) {
        A326182_next_sq();
        A326182_next_ns();
        uint64_t v;
        if (A326182_sq_pend < A326182_ns_pend) {
            v = A326182_sq_pend;
            A326182_sq_pend = 0;
        } else {
            v = A326182_ns_pend;
            A326182_ns_pend = 0;
        }
        if (A326182_cnt == A326182_cap) {
            A326182_cap = A326182_cap ? A326182_cap * 2 : 64;
            A326182_terms = (uint64_t *)realloc(A326182_terms, A326182_cap * sizeof(uint64_t));
        }
        A326182_terms[A326182_cnt++] = v;
    }
    return (seq_t)A326182_terms[n - 1];
}
