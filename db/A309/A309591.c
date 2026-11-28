/*
 * A309591  Numbers k with 1 zero in a fundamental period of A006190 mod k.
 * https://oeis.org/A309591
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   k is a term iff, in A006190(m) = 3*A006190(m-1) + A006190(m-2)
 *            with A006190(0)=0, A006190(1)=1 taken mod k, the first m>0 with
 *            A006190(m) == 0 (mod k) also has A006190(m+1) == 1 (mod k). That
 *            makes the period equal the rank of apparition, so there is
 *            exactly one zero per period. Computed by a sea...
 * Range:     u8 n <= 52, u16 n <= 3000, u32 n <= 3000, u64 n <= 3000,
 *            u128 n <= 3000, big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A322906_is_one(uint64_t k) {
    uint64_t x = 0, y = 1 % k;
    for (;;) {
        uint64_t t = (3 * y + x) % k;
        x = y;
        y = t;
        if (x == 0) return y == 1 % k;
    }
}

static uint64_t *A309591_terms = 0;
static size_t A309591_cnt = 0, A309591_cap = 0;
static uint64_t A309591_next = 1;

seq_t a(idx_t n) {
    while (A309591_cnt < (size_t)n) {
        if (A322906_is_one(A309591_next)) {
            if (A309591_cnt == A309591_cap) {
                A309591_cap = A309591_cap ? A309591_cap * 2 : 1024;
                A309591_terms = (uint64_t *)realloc(A309591_terms, A309591_cap * sizeof(uint64_t));
            }
            A309591_terms[A309591_cnt++] = A309591_next;
        }
        A309591_next++;
    }
    return (seq_t)A309591_terms[(size_t)n - 1];
}
