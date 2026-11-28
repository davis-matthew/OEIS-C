/*
 * A226014  Primes p such that A179382((p+1)/2) = (p-1)/(2^x) for some x>0.
 * https://oeis.org/A226014
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   search over primes p != 5 (in increasing order); keep p if p+1
 *            is a power of 2, or if c = A179382((p+1)/2) divides p-1 and
 *            (p-1)/c = 2^x for some x > 0
 * Range:     u8 n <= 32, u16 n <= 93, u32 n <= 93, u64 n <= 93, u128 n <= 93,
 *            big any n
 * Validated: partial, pass, 93 terms through n = 93 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t A226014_cycle(uint64_t n)
{
    uint64_t M = 2 * n - 1;
    uint64_t cur = 1, len = 0;
    do
    {
        uint64_t t = cur + M;
        while ((t & 1) == 0)
            t >>= 1;
        cur = t;
        ++len;
    } while (cur != 1);
    return len;
}

static bool A226014_ok(uint64_t p)
{
    if (((p + 1) & p) == 0)
        return true;
    uint64_t c = A226014_cycle((p + 1) / 2);
    if ((p - 1) % c != 0)
        return false;
    uint64_t q = (p - 1) / c;
    return q > 1 && (q & (q - 1)) == 0;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next = 3;

    while (cnt < (size_t)n)
    {
        uint64_t p = next;
        next += 2;
        if (p == 5 || !is_prime_u64(p))
            continue;
        if (!A226014_ok(p))
            continue;
        if (cnt == cap)
        {
            cap = cap ? cap * 2 : 64;
            terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
        }
        terms[cnt++] = p;
    }
    return (seq_t)terms[n - 1];
}
