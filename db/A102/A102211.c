/*
 * A102211  Numbers k with A102210(k) = 0.
 * https://oeis.org/A102211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k with A102210(k) = 0, i.e. no prime p has (p & k) =
 *            p. Found by a search over k, using submask enumeration
 * Range:     u8 n <= 69, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A102211_terms = NULL;
static size_t A102211_cnt = 0, A102211_cap = 0;
static uint64_t A102211_next = 1;

static bool A102211_ok(uint64_t k)
{
    uint64_t s = k;
    while (s) {
        if (s >= 2 && is_prime_u64(s)) return false;
        s = (s - 1) & k;
    }
    return true;
}

seq_t a(idx_t n)
{
    while (A102211_cnt < (size_t)n) {
        uint64_t k = A102211_next++;
        if (A102211_ok(k)) {
            if (A102211_cnt >= A102211_cap) {
                size_t nc = A102211_cap ? A102211_cap * 2 : 256;
                uint64_t *t = (uint64_t *)realloc(A102211_terms, nc * sizeof(uint64_t));
                if (!t) return 0;
                A102211_terms = t;
                A102211_cap = nc;
            }
            A102211_terms[A102211_cnt++] = k;
        }
    }
    return (seq_t)A102211_terms[(size_t)n - 1];
}
