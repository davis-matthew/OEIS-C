/*
 * A050223  Digit sums of hoax numbers A019506.
 * https://oeis.org/A050223
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007953(A019506(n)); search for the n-th hoax number
 *            (composite m whose digit sum equals the sum of digit sums of its
 *            distinct prime factors), then take its digit sum
 * Range:     u8 n <= 11, u16 n <= 2795, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   digit_sum, is_prime_seq, mem, smallest_prime_factor
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>
#include <stddef.h>
#include "../utils/digit_sum.h"
#include "../utils/is_prime_seq.h"
#include "../utils/smallest_prime_factor.h"
#include "../utils/mem.h"

static seq_t *A050223_cache = NULL;
static size_t A050223_len = 0;
static size_t A050223_cap = 0;
static uint64_t A050223_last = 3;

static unsigned int A050223_ds(uint64_t x)
{
    unsigned int s = 0;
    while (x > 0) {
        s += (unsigned int)(x % 10);
        x /= 10;
    }
    return s;
}

static unsigned int A050223_factor_sum(uint64_t x)
{
    unsigned int sum = 0;
    uint64_t m = x;
    while (m > 1) {
        uint64_t p = smallest_prime_factor(m);
        sum += A050223_ds(p);
        do {
            m /= p;
        } while (m % p == 0);
    }
    return sum;
}

seq_t a(idx_t n)
{
    if (A050223_cap == 0) {
        A050223_cap = 64;
        A050223_cache = mem_new(seq_t, A050223_cap);
        assert(A050223_cache != NULL);
    }
    while (A050223_len < (size_t)n) {
        uint64_t x = ++A050223_last;
        if (is_prime_seq((seq_t)x))
            continue;
        unsigned int d = A050223_ds(x);
        if (A050223_factor_sum(x) == d) {
            if (A050223_len == A050223_cap) {
                A050223_cap *= 2;
                seq_t *np = mem_resize(seq_t, A050223_cache, A050223_cap);
                assert(np != NULL);
                A050223_cache = np;
            }
            A050223_cache[A050223_len++] = (seq_t)d;
        }
    }
    return A050223_cache[n - 1];
}
