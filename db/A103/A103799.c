/*
 * A103799  Indices n such that A019565(n)+2 is prime.
 * https://oeis.org/A103799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th index m >= 0 with A019565(m)+2 prime; found by
 *            search over even m (odd m give an even A019565(m)+2 >= 4), with
 *            A019565(m) = Product_{k in bits of m} prime(k+1)
 * Range:     u8 n <= 11, u16 n <= 32, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static const uint32_t A019565_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static seq_t A019565_val(idx_t m)
{
    seq_t r = 1;
    unsigned bit = 0;
    while (m != 0) {
        if (m & 1ULL) r *= (seq_t)A019565_primes[bit];
        m >>= 1;
        ++bit;
    }
    return r;
}

static idx_t *A103799_cache = NULL;
static size_t A103799_count = 0, A103799_cap = 0;
static idx_t A103799_next = 0;   /* next m to test */

seq_t a(idx_t n)
{
    while (A103799_count < (size_t)n) {
        idx_t m = A103799_next;
        A103799_next += 2;       /* only even m can work (m = 0 included) */
        seq_t v = A019565_val(m) + 2;
        if (is_prime_seq(v)) {
            if (A103799_count == A103799_cap) {
                size_t nc = A103799_cap ? A103799_cap * 2 : 256;
                A103799_cache = (idx_t *)realloc(A103799_cache, nc * sizeof(idx_t));
                A103799_cap = nc;
            }
            A103799_cache[A103799_count++] = m;
        }
    }
    return (seq_t)A103799_cache[n - 1];
}
