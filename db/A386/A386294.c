/*
 * A386294  Nonsquarefree weak numbers k such that A053669(k) < A006530(k).
 * https://oeis.org/A386294
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with some prime squared dividing k and some prime
 *            dividing k exactly once, and A053669(k) < A006530(k); found by
 *            search
 * Range:     u8 n <= 60, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static bool A386294_ok(uint64_t k)
{
    uint64_t t = k, gpf = 1;
    bool has_sq = false, has_one = false;
    for (uint64_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            int c = 0;
            while (t % p == 0) { t /= p; ++c; }
            if (c >= 2) has_sq = true; else has_one = true;
            gpf = p;
        }
    }
    if (t > 1) { has_one = true; gpf = t; }
    if (!(has_sq && has_one)) return false;
    uint64_t q = 2;
    while (k % q == 0) {
        ++q;
        while (q < gpf) {
            bool prime = true;
            for (uint64_t d = 2; d * d <= q; ++d)
                if (q % d == 0) { prime = false; break; }
            if (prime) break;
            ++q;
        }
        if (q >= gpf) return false;
    }
    return q < gpf;
}

seq_t a(idx_t n)
{
    static uint64_t *cache = NULL;
    static size_t len = 0, cap = 0;
    static uint64_t next = 2;
    if (n == 0) return (seq_t)0;
    while (len < (size_t)n) {
        uint64_t k = next++;
        if (A386294_ok(k)) {
            if (len == cap) {
                cap = cap ? cap * 2 : 256;
                cache = (uint64_t *)realloc(cache, cap * sizeof(uint64_t));
                if (!cache) { len = cap = 0; return (seq_t)0; }
            }
            cache[len++] = k;
        }
    }
    return (seq_t)cache[(size_t)n - 1];
}
