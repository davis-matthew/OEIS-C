/*
 * A122516  Primes in A046992.
 * https://oeis.org/A122516
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Prime[A122933(n)]; computed by a search: the n-th prime
 *            among the partial sums S(m) = Sum_{i=1..m} pi(i) (A046992),
 *            taken in increasing m
 * Range:     u8 n <= 11, u16 n <= 138, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cap = 0;
    static size_t len = 0;
    static uint64_t cur_m = 0;
    static uint64_t cur_pi = 0;
    static uint64_t cur_sum = 0;

    while (len < (size_t)n) {
        cur_m++;
        if (is_prime((idx_t)cur_m)) cur_pi++;
        cur_sum += cur_pi;
        if (is_prime((idx_t)cur_sum)) {
            if (len == cap) {
                size_t nc = cap ? cap * 2 : 64;
                cache = mem_resize(seq_t, cache, nc);
                cap = nc;
            }
            cache[len++] = (seq_t)cur_sum;
        }
    }
    return cache[n - 1];
}
