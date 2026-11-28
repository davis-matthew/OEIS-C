/*
 * A083476  Positions of 0's in A083475.
 * https://oeis.org/A083476
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th m >= 1 such that A083475(m) = 0, i.e. no k in 1..m
 *            with m*k a palindrome (search with early exit)
 * Range:     u8 n <= 5, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   is_palindrome, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_palindrome.h"
#include "../utils/mem.h"

static idx_t *A083476_terms = NULL;
static size_t A083476_count = 0;
static size_t A083476_cap = 0;
static idx_t A083476_next = 1;

static bool A083476_has_pal(idx_t m) {
    for (idx_t k = 1; k <= m; ++k) {
        seq_t prod = (seq_t)m * (seq_t)k;
        if (is_palindrome(prod)) return true;
    }
    return false;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (A083476_count < (size_t)n) {
        idx_t m = A083476_next++;
        if (!A083476_has_pal(m)) {
            if (A083476_count == A083476_cap) {
                size_t nc = A083476_cap ? A083476_cap * 2 : 64;
                A083476_terms = (idx_t *)realloc(A083476_terms, nc * sizeof(idx_t));
                A083476_cap = nc;
            }
            A083476_terms[A083476_count++] = m;
        }
    }
    return (seq_t)A083476_terms[n - 1];
}
