/*
 * A175285  Numbers n with property that 42*n+37 is in A175284.
 * https://oeis.org/A175285
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A175284(m) - 37)/42 over the terms A175284(m) == 37 (mod
 *            42); search over p = k^2+3k+9 (k >= 0) with p and p^2+3p+9 both
 *            prime
 * Range:     u8 n <= 3, u16 n <= 21, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

static seq_t *A175285_cache = NULL;
static size_t A175285_size = 0;
static size_t A175285_cap = 0;
static uint64_t A175285_next_k = 0;

static void A175285_push(seq_t v)
{
    if (A175285_size >= A175285_cap) {
        size_t nc = A175285_cap ? A175285_cap * 2 : 16;
        seq_t *t = mem_resize(seq_t, A175285_cache, nc);
        if (!t) abort();
        A175285_cache = t;
        A175285_cap = nc;
    }
    A175285_cache[A175285_size++] = v;
}

seq_t a(idx_t n)
{
    while (A175285_size <= (size_t)n) {
        uint64_t k = A175285_next_k++;
        uint64_t p = k * k + 3 * k + 9;
        if (p < 37) continue;
        if (p % 42 != 37) continue;
        if (!is_prime((idx_t)p)) continue;
        uint64_t q = p * p + 3 * p + 9;
        if (!is_prime((idx_t)q)) continue;
        A175285_push((seq_t)((p - 37) / 42));
    }
    return A175285_cache[(size_t)n];
}
