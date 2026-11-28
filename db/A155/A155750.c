/*
 * A155750  First differences of A031215.
 * https://oeis.org/A155750
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = prime(2n+2) - prime(2n) = A031131(2n)
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint32_t A155750_prime(uint64_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz = 0, cap = 0;
    static uint32_t cand = 3;

    if (cap == 0) {
        cap = 16;
        pr = (uint32_t *)malloc(cap * sizeof(uint32_t));
        if (!pr) abort();
        pr[sz++] = 2;
    }
    while (sz < (size_t)k) {
        uint32_t p = cand;
        int ok = 1;
        for (size_t i = 1; i < sz; ++i) {
            uint64_t q = pr[i];
            if (q * q > (uint64_t)p) break;
            if (p % q == 0) { ok = 0; break; }
        }
        cand += 2;
        if (!ok) continue;
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
    }
    return pr[(size_t)k - 1];
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    uint64_t m = (uint64_t)n * 2;
    uint32_t hi = A155750_prime(m + 2);
    uint32_t lo = A155750_prime(m);
    return (seq_t)(hi - lo);
}
