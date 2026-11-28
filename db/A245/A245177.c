/*
 * A245177  Inefficient primes.
 * https://oeis.org/A245177
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that p divides A000085(m) for some m <
 *            p, with A000085(m) = A000085(m-1) + (m-1)*A000085(m-2),
 *            A000085(0) = A000085(1) = 1. Computed by a search: iterate the
 *            recurrence mod p for each prime p
 * Range:     u8 n <= 33, u16 n <= 1428, u32 n <= 1428, u64 n <= 1428,
 *            u128 n <= 1428, big any n
 * Validated: full, pass, 1428 terms through n = 1428 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A245177_isprime(uint64_t x)
{
    uint64_t d;
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static bool A245177_inefficient(uint64_t p)
{
    uint64_t prev = 1 % p, cur = 1 % p, m;
    for (m = 2; m < p; m++) {
        uint64_t next = (cur + (m - 1) * prev) % p;
        prev = cur;
        cur = next;
        if (cur == 0) return true;
    }
    return false;
}

static uint64_t *A245177_list = 0;
static size_t A245177_cnt = 0, A245177_cap = 0;
static uint64_t A245177_next = 2;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A245177_cnt < (size_t)n) {
        uint64_t p = A245177_next++;
        if (!A245177_isprime(p)) continue;
        if (!A245177_inefficient(p)) continue;
        if (A245177_cnt == A245177_cap) {
            size_t nc = A245177_cap ? A245177_cap * 2 : 256;
            uint64_t *nl = (uint64_t *)realloc(A245177_list, nc * sizeof(uint64_t));
            if (!nl) return (seq_t)0;
            A245177_list = nl;
            A245177_cap = nc;
        }
        A245177_list[A245177_cnt++] = p;
    }
    return (seq_t)A245177_list[n - 1];
}
