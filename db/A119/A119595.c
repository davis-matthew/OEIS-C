/*
 * A119595  Primes for which the weight as defined in A117078 is 15 and the
 *          gap as defined in A001223 is 8.
 * https://oeis.org/A119595
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) = n-th prime p with p+8 the next prime and least
 *            k>8 with p mod k = 8 equal to 15 (p = 30i-7; p mod k != 8 for
 *            k=9..14)
 * Range:     u8 none, u16 n <= 105, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A119595_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    if (x % 3 == 0) return x == 3;
    for (uint64_t d = 5; d * d <= x; d += 6) {
        if (x % d == 0 || x % (d + 2) == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t cur = 23;   /* next candidate, p = 23 mod 30 */

    if (n < 1) return 0;
    while (cnt < (size_t)n) {
        uint64_t p = cur;
        cur += 30;
        /* p mod 15 == 8 holds; need no k in 9..14 with p mod k == 8 */
        bool ok = true;
        for (uint64_t k = 9; k <= 14; k++)
            if (p % k == 8) { ok = false; break; }
        if (!ok) continue;
        if (!A119595_isp(p + 8)) continue;
        if (!A119595_isp(p)) continue;
        if (A119595_isp(p + 2) || A119595_isp(p + 4) || A119595_isp(p + 6)) continue;
        if (cnt == cap) {
            cap = cap ? cap * 2 : 64;
            terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            if (!terms) abort();
        }
        terms[cnt++] = p;
    }
    return (seq_t)terms[(size_t)n - 1];
}
