/*
 * A103508  a(n) = 1 + 2 * least i such that A103507(i)=n+1, 0 if no such i
 *          exists.
 * https://oeis.org/A103508
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard
 * Formula:   a(n) = 1 + 2*least i with A103507(i) = n+1, i.e. the least odd m
 *            = 2i+1 whose smallest j>1 with m - 2*prime(j) an odd prime is j
 *            = n+1; found by search
 * Range:     u8 n <= 7, u16 n <= 38, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t need = (size_t)n + 1;          /* primes p_1..p_{n+1} */
    uint64_t *pr = (uint64_t *)malloc((need + 1) * sizeof(uint64_t));
    if (!pr) return 0;
    size_t cnt = 0;
    for (uint64_t c = 2; cnt < need; ++c) {
        bool ok = true;
        for (size_t k = 0; k < cnt && pr[k] * pr[k] <= c; ++k)
            if (c % pr[k] == 0) { ok = false; break; }
        if (ok) pr[cnt++] = c;
    }
    /* pr[j-1] = p_j */
    uint64_t m = 2 * pr[need - 1] + 3;
    const uint64_t cap = (uint64_t)1 << 40;
    seq_t result = 0;
    for (; m < cap; m += 2) {
        bool good = false;
        for (size_t j = 2; j <= need; ++j) {
            uint64_t t = m - 2 * pr[j - 1];
            if (is_prime_u64(t)) { good = (j == need); break; }
        }
        if (good) { result = (seq_t)m; break; }
    }
    free(pr);
    return result;
}
