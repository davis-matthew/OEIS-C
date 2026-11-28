/*
 * A048204  a(n) = T(n+1,n), array T given by A048201.
 * https://oeis.org/A048204
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A004978(n+2) - 2; A004978 computed greedily with a bitset
 *            of differences seen so far
 * Range:     u8 n <= 14, u16 n <= 218, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *A004978_terms = NULL;   /* terms[1..count] */
static idx_t A004978_terms_cap = 0;
static idx_t A004978_count = 0;

static uint64_t *A004978_bits = NULL;
static uint64_t A004978_bits_words = 0;
static uint64_t A004978_min_missing = 1;

static void A004978_ensure_bits(uint64_t maxval) {
    uint64_t need = maxval / 64 + 1;
    if (need <= A004978_bits_words) return;
    uint64_t nw = A004978_bits_words ? A004978_bits_words : 1024;
    while (nw < need) nw *= 2;
    uint64_t *nb = (uint64_t *)realloc(A004978_bits, (size_t)nw * sizeof(uint64_t));
    memset(nb + A004978_bits_words, 0, (size_t)(nw - A004978_bits_words) * sizeof(uint64_t));
    A004978_bits = nb;
    A004978_bits_words = nw;
}

static void A004978_add_term(uint64_t v) {
    if (A004978_count + 1 >= A004978_terms_cap) {
        idx_t nc = A004978_terms_cap ? A004978_terms_cap * 2 : 1024;
        A004978_terms = (uint64_t *)realloc(A004978_terms, (size_t)(nc + 1) * sizeof(uint64_t));
        A004978_terms_cap = nc;
    }
    A004978_count++;
    A004978_terms[A004978_count] = v;
    A004978_ensure_bits(v);
    for (idx_t k = 1; k < A004978_count; k++) {
        uint64_t d = v - A004978_terms[k];
        A004978_bits[d >> 6] |= (uint64_t)1 << (d & 63);
    }
}

static uint64_t A004978_get(idx_t n) {
    if (A004978_count == 0) {
        A004978_add_term(1);
        A004978_add_term(2);
    }
    while (A004978_count < n) {
        A004978_ensure_bits(A004978_min_missing + 64);
        while ((A004978_bits[A004978_min_missing >> 6] >> (A004978_min_missing & 63)) & 1) {
            A004978_min_missing++;
            A004978_ensure_bits(A004978_min_missing + 64);
        }
        A004978_add_term(A004978_terms[A004978_count] + A004978_min_missing);
    }
    return A004978_terms[n];
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    return (seq_t)(A004978_get(n + 2) - 2);
}
