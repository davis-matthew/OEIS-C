/*
 * A179652  (A175600(n)-5)/48 or A112559(n)/3.
 * https://oeis.org/A179652
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A175600(n)-5)/48, where A175600 lists primes p = 4k+1
 *            with k a prime of the form 4m+1; computed by a search with
 *            memoization
 * Range:     u8 n <= 33, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *a179652_arr = NULL;
static size_t a179652_len = 0;
static size_t a179652_cap = 0;
static uint64_t a179652_next_k = 5;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (a179652_len < (size_t)n) {
        uint64_t k = a179652_next_k;
        a179652_next_k += 4;
        if (!is_prime_u64(k)) continue;
        uint64_t p = 4 * k + 1;
        if (!is_prime_u64(p)) continue;
        if (a179652_len == a179652_cap) {
            size_t nc = a179652_cap ? a179652_cap * 2 : 64;
            a179652_arr = (uint64_t *)realloc(a179652_arr, nc * sizeof(uint64_t));
            a179652_cap = nc;
        }
        a179652_arr[a179652_len++] = (p - 5) / 48;
    }
    return (seq_t)a179652_arr[n - 1];
}
