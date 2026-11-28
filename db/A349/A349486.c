/*
 * A349486  a(1) = 2. a(n) is the smallest number in A349484, which is not an
 *          earlier term and for which a(n-1) + a(n) is in A349484.
 * https://oeis.org/A349486
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1)=2; a(n) = smallest term c of A349484 (Niven numbers whose
 *            arithmetic derivative is Niven), not already used, with a(n-1)+c
 *            also in A349484. Computed by greedy search
 * Range:     u8 n <= 18, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t A349486_dsum(uint64_t v) {
    uint64_t s = 0;
    while (v) { s += v % 10; v /= 10; }
    return s;
}

static bool A349486_niven(uint64_t v) {
    uint64_t s = A349486_dsum(v);
    if (s == 0) return false;
    return v % s == 0;
}

static uint64_t A349486_deriv(uint64_t m) {
    uint64_t t = m, d = 0;
    for (uint64_t p = 2; p * p <= t; p += (p == 2 ? 1 : 2)) {
        if (t % p == 0) {
            unsigned e = 0;
            while (t % p == 0) { t /= p; e++; }
            d += (m / p) * e;
        }
    }
    if (t > 1) d += m / t;
    return d;
}

static bool A349486_member(uint64_t m) {
    if (m < 2) return false;
    if (!A349486_niven(m)) return false;
    return A349486_niven(A349486_deriv(m));
}

static uint64_t *A349486_terms = NULL;
static size_t A349486_nterms = 0, A349486_tcap = 0;
static uint64_t *A349486_mem = NULL;
static unsigned char *A349486_used = NULL;
static size_t A349486_mcnt = 0, A349486_mcap = 0;
static uint64_t A349486_next = 1;

static void A349486_add_member(void) {
    for (;;) {
        A349486_next++;
        if (A349486_member(A349486_next)) break;
    }
    if (A349486_mcnt == A349486_mcap) {
        A349486_mcap = A349486_mcap ? A349486_mcap * 2 : 64;
        A349486_mem = (uint64_t *)realloc(A349486_mem, A349486_mcap * sizeof(uint64_t));
        A349486_used = (unsigned char *)realloc(A349486_used, A349486_mcap);
    }
    A349486_mem[A349486_mcnt] = A349486_next;
    A349486_used[A349486_mcnt] = 0;
    A349486_mcnt++;
}

seq_t a(idx_t n) {
    while (A349486_nterms < (size_t)n) {
        if (A349486_nterms == A349486_tcap) {
            A349486_tcap = A349486_tcap ? A349486_tcap * 2 : 64;
            A349486_terms = (uint64_t *)realloc(A349486_terms, A349486_tcap * sizeof(uint64_t));
        }
        if (A349486_nterms == 0) {
            while (A349486_mcnt == 0) A349486_add_member();
            /* 2 is the first member */
            A349486_used[0] = 1;
            A349486_terms[0] = A349486_mem[0];
            A349486_nterms = 1;
            continue;
        }
        uint64_t prev = A349486_terms[A349486_nterms - 1];
        for (size_t k = 0;; k++) {
            while (k >= A349486_mcnt) A349486_add_member();
            if (A349486_used[k]) continue;
            if (A349486_member(prev + A349486_mem[k])) {
                A349486_used[k] = 1;
                A349486_terms[A349486_nterms++] = A349486_mem[k];
                break;
            }
        }
    }
    return (seq_t)A349486_terms[(size_t)n - 1];
}
