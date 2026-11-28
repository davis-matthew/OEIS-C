/*
 * A177951  a(n) = PrimePi(A066903(n)), the index of A066903(n) in the primes.
 * https://oeis.org/A177951
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = PrimePi(A066903(n)); A066903 = primes among Collatz step
 *            counts A006577(m), found by a scan; PrimePi by counting primes
 *            with trial division
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A177951_terms = NULL;
static size_t A177951_cnt = 0, A177951_cap = 0;
static uint64_t A177951_next_m = 1;

static uint32_t A177951_collatz(uint64_t m)
{
    unsigned __int128 x = m;
    uint32_t steps = 0;
    while (x != 1) {
        if ((x & 1) == 0) x >>= 1;
        else x = 3 * x + 1;
        steps++;
    }
    return steps;
}

static bool A177951_isprime(uint32_t v)
{
    if (v < 2) return false;
    if (v < 4) return true;
    if (v % 2 == 0) return false;
    for (uint32_t d = 3; (uint64_t)d * d <= v; d += 2)
        if (v % d == 0) return false;
    return true;
}

static uint32_t A177951_pi(uint32_t v)
{
    uint32_t c = 0;
    for (uint32_t i = 2; i <= v; i++)
        if (A177951_isprime(i)) c++;
    return c;
}

seq_t a(idx_t n)
{
    size_t need = (size_t)n;
    while (A177951_cnt < need) {
        uint32_t s = A177951_collatz(A177951_next_m++);
        if (A177951_isprime(s)) {
            if (A177951_cnt == A177951_cap) {
                size_t nc = A177951_cap ? A177951_cap * 2 : 1024;
                A177951_terms = (uint32_t *)realloc(A177951_terms, nc * sizeof(uint32_t));
                A177951_cap = nc;
            }
            A177951_terms[A177951_cnt++] = s;
        }
    }
    return (seq_t)A177951_pi(A177951_terms[need - 1]);
}
