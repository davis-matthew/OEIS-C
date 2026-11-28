/*
 * A139690  a(n) = A109611(n) + 2.
 * https://oeis.org/A139690
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A109611(n) + 2, where A109611 lists the primes p with p+2
 *            prime or semiprime (Chen primes); computed by scanning integers
 * Range:     u8 n <= 41, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static bool A139690_isprime(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d <= n / d; d += 2)
        if (n % d == 0) return false;
    return true;
}

static bool A139690_issemi(uint64_t x)
{
    if (x < 4) return false;
    uint64_t d = 0;
    if (x % 2 == 0) d = 2;
    else {
        for (uint64_t k = 3; k <= x / k; k += 2)
            if (x % k == 0) { d = k; break; }
    }
    if (d == 0) return false;
    return A139690_isprime(x / d);
}

static uint64_t A139690_next = 2;
static uint64_t A139690_size = 0;
static uint64_t A139690_cap = 0;
static uint64_t *A139690_cache = NULL;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A139690_size < n) {
        uint64_t p = A139690_next++;
        if (A139690_isprime(p) && (A139690_isprime(p + 2) || A139690_issemi(p + 2))) {
            if (A139690_size >= A139690_cap) {
                uint64_t nc = A139690_cap ? A139690_cap * 2 : 64;
                A139690_cache = mem_resize(uint64_t, A139690_cache, nc);
                A139690_cap = nc;
            }
            A139690_cache[A139690_size++] = p;
        }
    }
    return (seq_t)A139690_cache[n - 1] + 2;
}
