/*
 * A207820  Let A = A025584. a(n) is the smallest A(m) such that the interval
 *          (A(m)*n, A(m+1)*n) contains no primes from A.
 * https://oeis.org/A207820
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest A(m), A = A025584, such that no term of A lies
 *            strictly between A(m)*n and A(m+1)*n; found by a search over a
 *            sieve of primes that grows by doubling as needed
 * Range:     u8 n <= 3, u16 n <= 15, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *A207820_comp = NULL;   /* odd-only composite bitset */
static uint64_t A207820_lim = 0;

static void A207820_grow(uint64_t need)
{
    uint64_t S = A207820_lim ? A207820_lim : ((uint64_t)1 << 20);
    while (S < need) S *= 2;
    if (S <= A207820_lim) return;
    size_t bytes = (size_t)((S >> 4) + 2);
    uint8_t *c = (uint8_t *)malloc(bytes);
    if (!c) return;
    memset(c, 0, bytes);
    for (uint64_t i = 3; i * i <= S; i += 2)
    {
        uint64_t k = i >> 1;
        if (c[k >> 3] & (1u << (k & 7))) continue;
        for (uint64_t j = i * i; j <= S; j += 2 * i)
        {
            uint64_t t = j >> 1;
            c[t >> 3] |= (uint8_t)(1u << (t & 7));
        }
    }
    free(A207820_comp);
    A207820_comp = c;
    A207820_lim = S;
}

static bool A207820_isprime(uint64_t x)
{
    if (x == 2) return true;
    if (x < 2 || (x & 1) == 0) return false;
    uint64_t k = x >> 1;
    return !(A207820_comp[k >> 3] & (1u << (k & 7)));
}

static bool A207820_inA(uint64_t x)
{
    if (!A207820_isprime(x)) return false;
    if (x <= 3) return true;
    return !A207820_isprime(x - 2);
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    uint64_t N = (uint64_t)n;
    A207820_grow((uint64_t)1 << 20);

    uint64_t p = 2;
    uint64_t r = 0;   /* smallest A member > p*N found so far (monotone) */
    for (;;)
    {
        /* find q = next member of A after p */
        uint64_t q = p + 1;
        for (;;)
        {
            if (q > A207820_lim) A207820_grow(A207820_lim * 2);
            if (A207820_inA(q)) break;
            q++;
        }
        uint64_t lo = p * N, hi = q * N;
        if (hi > A207820_lim) { A207820_grow(hi + 1); continue; }

        if (r <= lo) r = lo + 1;
        while (r < hi && !A207820_inA(r)) r++;
        if (r >= hi) return (seq_t)p;
        p = q;
    }
}
