/*
 * A134460  First differences of A067186.
 * https://oeis.org/A134460
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = b(n+1) - b(n), where b = A067186 is the increasing list
 *            of k with (k^2+k+2)/2 prime; computed by a forward search with
 *            cached terms
 * Range:     u8 n <= 102, u16 n <= 102, u32 n <= 102, u64 n <= 102,
 *            u128 n <= 102, big any n
 * Validated: partial, pass, 102 terms through n = 102 (2026-11-21)
 * Helpers:   is_prime_u128, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u128.h"
#include "../utils/is_prime_u64.h"

static bool A134460_prime_cn(uint64_t k)
{
    unsigned __int128 v = ((unsigned __int128)k * ((unsigned __int128)k + 1)) / 2 + 1;
    if ((v >> 64) == 0) return is_prime_u64((uint64_t)v);
    return is_prime_u128((__uint128_t)v);
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t count = 0, cap = 0;
    static uint64_t next = 1;

    if (n == 0) return 0;
    while (count < (size_t)n + 1) {
        if (A134460_prime_cn(next)) {
            if (count == cap) {
                size_t nc = cap ? cap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(terms, nc * sizeof(uint64_t));
                if (!t) abort();
                terms = t;
                cap = nc;
            }
            terms[count++] = next;
        }
        next++;
    }
    return (seq_t)(terms[n] - terms[n - 1]);
}
