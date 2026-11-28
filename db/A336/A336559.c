/*
 * A336559  Numbers k, not powers of primes, such that A336456(k) =
 *          Product_{p^e|k} A336456(p^e). Here each p^e is the maximal power
 *          of prime p that divides k, and A336456(k) =
 *          A335915(sigma(sigma(k))).
 * https://oeis.org/A336559
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (k>1, not a prime power) with A336456(k) =
 *            Product_{p^e||k} A336456(p^e); found by incremental search,
 *            memoized
 * Range:     u8 n <= 89, u16 n <= 14105, u32 n <= 25000, u64 n <= 25000,
 *            u128 n <= 25000, big any n
 * Validated: full, pass, 25000 terms through n = 25000 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

static uint64_t A336559_sigma(uint64_t m)
{
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    uint64_t s = 1;
    if (m <= 1) return 1;
    factor_u64(m, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t term = 1, pw = 1;
        for (uint64_t j = 0; j < ex[i]; ++j) {
            pw *= pr[i];
            term += pw;
        }
        s *= term;
    }
    return s;
}

static uint64_t A336559_f(uint64_t m)
{
    uint64_t s2 = A336559_sigma(A336559_sigma(m));
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    uint64_t res = 1;
    if (s2 <= 1) return 1;
    factor_u64(s2, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i) {
        if (pr[i] == 2) continue;
        uint64_t v = pr[i] * pr[i] - 1;
        while ((v & 1) == 0) v >>= 1;
        for (uint64_t j = 0; j < ex[i]; ++j) res *= v;
    }
    return res;
}

static bool A336559_test(uint64_t k)
{
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(k, pr, ex, &cnt);
    if (cnt < 2) return false;
    uint64_t prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t pe = 1;
        for (uint64_t j = 0; j < ex[i]; ++j) pe *= pr[i];
        prod *= A336559_f(pe);
    }
    return prod == A336559_f(k);
}

seq_t a(idx_t n)
{
    static uint64_t *terms = 0;
    static size_t count = 0, cap = 0;
    static uint64_t next_k = 2;
    while (count < (size_t)n) {
        if (A336559_test(next_k)) {
            if (count == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[count++] = next_k;
        }
        ++next_k;
    }
    return (seq_t)terms[n - 1];
}
