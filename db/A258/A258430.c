/*
 * A258430  Primes in A088580.
 * https://oeis.org/A258430
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A088580(A065512(n)) = 1 + sigma(k), where k is the n-th
 *            integer with 1 + sigma(k) prime; computed by a search over k
 *            with caching
 * Range:     u8 n <= 38, u16 n <= 2967, u32 n <= 2967, u64 n <= 2967,
 *            u128 n <= 2967, big any n
 * Validated: full, pass, 2967 terms through n = 2967 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static uint64_t A258430_sigma(uint64_t n)
{
    uint64_t result = 1;
    uint64_t t = n;
    for (uint64_t p = 2; p * p <= t; p += (p == 2 ? 1 : 2)) {
        if (t % p == 0) {
            uint64_t term = 1, pw = 1;
            while (t % p == 0) {
                t /= p;
                pw *= p;
                term += pw;
            }
            result *= term;
        }
    }
    if (t > 1) result *= (t + 1);
    return result;
}

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cap = 0;
    static size_t len = 0;
    static uint64_t next_k = 1;

    if (n == 0) return (seq_t)0;

    while ((idx_t)len < n) {
        uint64_t s = A258430_sigma(next_k) + 1;
        if (is_prime_u64(s)) {
            if (len == cap) {
                size_t nc = cap ? cap * 2 : 64;
                seq_t *tmp = mem_resize(seq_t, cache, nc);
                if (!tmp) abort();
                cache = tmp;
                cap = nc;
            }
            cache[len++] = (seq_t)s;
        }
        ++next_k;
    }
    return cache[(size_t)(n - 1)];
}
