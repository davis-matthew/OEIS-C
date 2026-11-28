/*
 * A108729  Numbers k that divide A076127(k); or k such that A076127(k) is a
 *          Niven number.
 * https://oeis.org/A108729
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn, more
 * Formula:   search: k is a term iff A076127(k) == 0 (mod k), where
 *            A076127(i) = 10^i * A076127(i-1) + 1, A076127(0) = 0, evaluated
 *            mod k
 * Range:     u8 n <= 11, u16 n <= 25, u32 n <= 25, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint64_t *A108729_found = NULL;
static size_t A108729_count = 0;
static size_t A108729_cap = 0;
static uint64_t A108729_next_k = 1;

/* Returns 1 if k divides A076127(k), computed modulo k. */
static int A108729_divides(uint64_t k) {
    uint64_t r = 0;            /* A076127(i) mod k */
    uint64_t p = 10 % k;       /* 10^i mod k */
    uint64_t i;
    for (i = 1; i <= k; ++i) {
        r = (r * p + 1) % k;
        p = (p * 10) % k;
    }
    return r == 0;
}

seq_t a(idx_t n) {
    while (A108729_count < (size_t)n) {
        uint64_t k = A108729_next_k++;
        if (A108729_divides(k)) {
            if (A108729_count == A108729_cap) {
                size_t nc = A108729_cap ? A108729_cap * 2 : 64;
                uint64_t *nb = (uint64_t *)realloc(A108729_found, nc * sizeof(uint64_t));
                if (!nb) return 0;
                A108729_found = nb;
                A108729_cap = nc;
            }
            A108729_found[A108729_count++] = k;
        }
    }
    return (seq_t)A108729_found[(size_t)(n - 1)];
}
