/*
 * A141262  Mancala numbers that are prime numbers.
 * https://oeis.org/A141262
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime in A007952, found by search: for m = 1, 2, ...
 *            compute A007952(m) (i = 0; for j from m down to 1: i = 1 + i +
 *            floor(i/j)) and keep it if it is prime
 * Range:     u8 n <= 15, u16 n <= 122, u32 n <= 250, u64 n <= 250,
 *            u128 n <= 250, big any n
 * Validated: full, pass, 250 terms through n = 250 (2026-11-26)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static seq_t A007952_a(idx_t m) {
    seq_t i = 0;
    for (idx_t j = m; j > 0; j--) {
        i = 1 + i + i / j;
    }
    return i;
}

static idx_t *a141262_ms = NULL;
static idx_t a141262_cnt = 0;
static idx_t a141262_cap = 0;
static idx_t a141262_next = 1;

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    while (a141262_cnt < n) {
        seq_t v = A007952_a(a141262_next);
        if (is_prime_seq(v)) {
            if (a141262_cnt >= a141262_cap) {
                idx_t nc = a141262_cap ? a141262_cap * 2 : 256;
                idx_t *p = (idx_t *)realloc(a141262_ms, (size_t)nc * sizeof(idx_t));
                if (!p) return (seq_t)0;
                a141262_ms = p;
                a141262_cap = nc;
            }
            a141262_ms[a141262_cnt++] = a141262_next;
        }
        a141262_next++;
    }
    return A007952_a(a141262_ms[n - 1]);
}
