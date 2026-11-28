/*
 * A161597  Numbers such that TITO(n) = n, where TITO(n) = A161594(n).
 * https://oeis.org/A161597
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that A161594(k) = k; found by a sequential
 *            search with memoization
 * Range:     u8 n <= 47, u16 n <= 1524, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64, ipow_idx, reverse_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"
#include "../utils/reverse_digits.h"

static seq_t A161594_a(idx_t n)
{
    uint64_t primes[64];
    uint64_t exponents[64];
    size_t cnt;
    factor_u64(n, primes, exponents, &cnt);
    seq_t prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        seq_t revp = reverse_digits((seq_t)primes[i]);
        seq_t pw = ipow_idx(revp, (idx_t)exponents[i]);
        prod = prod * pw;
    }
    return reverse_digits(prod);
}

static uint64_t *tito_terms = NULL;
static size_t tito_count = 0;
static size_t tito_cap = 0;
static uint64_t tito_next = 1;

seq_t a(idx_t n)
{
    while (tito_count < (size_t)n) {
        uint64_t k = tito_next++;
        if (A161594_a((idx_t)k) == (seq_t)k) {
            if (tito_count == tito_cap) {
                size_t nc = tito_cap ? tito_cap * 2 : 1024;
                uint64_t *p = (uint64_t *)realloc(tito_terms, nc * sizeof(uint64_t));
                if (!p) return 0;
                tito_terms = p;
                tito_cap = nc;
            }
            tito_terms[tito_count++] = k;
        }
    }
    return (seq_t)tito_terms[n - 1];
}
