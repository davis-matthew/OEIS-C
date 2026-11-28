/*
 * A065063  Numbers k such that A065608(k) is a square.
 * https://oeis.org/A065063
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: k is a term iff sigma(k) - tau(k) is a perfect square;
 *            sigma and tau come from a segmented divisor sieve
 * Range:     u8 n <= 13, u16 n <= 153, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_square_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_square_u64.h"

#define A065063_BLOCK 65536

static uint64_t *A065063_terms = NULL;
static uint64_t A065063_cnt = 0;
static uint64_t A065063_cap = 0;
static uint64_t A065063_lo = 1;   /* next block start */

static uint64_t A065063_sig[A065063_BLOCK];
static uint64_t A065063_tau[A065063_BLOCK];

static void A065063_push(uint64_t k) {
    if (A065063_cnt == A065063_cap) {
        uint64_t nc = A065063_cap ? A065063_cap * 2 : 1024;
        uint64_t *p = (uint64_t *)realloc(A065063_terms, (size_t)nc * sizeof(uint64_t));
        if (!p) return;
        A065063_terms = p;
        A065063_cap = nc;
    }
    A065063_terms[A065063_cnt++] = k;
}

static void A065063_block(void) {
    uint64_t lo = A065063_lo;
    uint64_t hi = lo + A065063_BLOCK - 1;
    uint64_t i;
    for (i = 0; i < A065063_BLOCK; i++) { A065063_sig[i] = 0; A065063_tau[i] = 0; }
    for (uint64_t d = 1; d * d <= hi; d++) {
        uint64_t start = d * d;
        if (start < lo) {
            start = ((lo + d - 1) / d) * d;
        }
        uint64_t q = start / d;
        for (uint64_t m = start; m <= hi; m += d, q++) {
            uint64_t idx = m - lo;
            if (q == d) {
                A065063_sig[idx] += d;
                A065063_tau[idx] += 1;
            } else {
                A065063_sig[idx] += d + q;
                A065063_tau[idx] += 2;
            }
        }
    }
    for (i = 0; i < A065063_BLOCK; i++) {
        uint64_t v = A065063_sig[i] - A065063_tau[i];
        if (v == 0 || is_square_u64(v)) A065063_push(lo + i);
    }
    A065063_lo = hi + 1;
}

seq_t a(idx_t n) {
    uint64_t want = (uint64_t)n;
    if (want == 0) return 0;
    while (A065063_cnt < want) A065063_block();
    return (seq_t)A065063_terms[want - 1];
}
