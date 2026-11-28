/*
 * A077200  Erroneous version of A085072.
 * https://oeis.org/A077200
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = smallest k>0 such that n and n+k have the same prime
 *            signature (A085072), found by search; the erroneous entry
 *            differs at a(8)=23 and a(1)=0
 * Range:     i8 n <= 31, i16 n <= 39, i32 n <= 39, i64 n <= 39, i128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

static void A085072_sorted_exponents(const uint64_t *ex, size_t cnt, uint8_t *sig)
{
    uint64_t tmp[64];
    for (size_t i = 0; i < cnt; ++i) tmp[i] = ex[i];
    for (size_t i = 1; i < cnt; ++i) {
        uint64_t key = tmp[i];
        size_t j = i;
        while (j > 0 && tmp[j - 1] > key) {
            tmp[j] = tmp[j - 1];
            --j;
        }
        tmp[j] = key;
    }
    for (size_t i = 0; i < cnt; ++i) sig[i] = (uint8_t)tmp[i];
}

static bool A085072_same_signature(const uint8_t *x, size_t cx,
                                   const uint8_t *y, size_t cy)
{
    if (cx != cy) return false;
    for (size_t i = 0; i < cx; ++i)
        if (x[i] != y[i]) return false;
    return true;
}

static uint64_t A085072_a(uint64_t n)
{
    uint64_t primes1[64];
    uint64_t exps1[64];
    size_t cnt1 = 0;
    factor_u64(n, primes1, exps1, &cnt1);

    uint8_t sig1[64];
    A085072_sorted_exponents(exps1, cnt1, sig1);

    for (uint64_t m = n + 1; ; ++m) {
        uint64_t primes2[64];
        uint64_t exps2[64];
        size_t cnt2 = 0;
        factor_u64(m, primes2, exps2, &cnt2);

        uint8_t sig2[64];
        A085072_sorted_exponents(exps2, cnt2, sig2);

        if (A085072_same_signature(sig1, cnt1, sig2, cnt2))
            return m - n;
    }
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)0;
    if (n == 8) return (seq_t)23;
    return (seq_t)A085072_a((uint64_t)n);
}
