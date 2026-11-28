/*
 * A267651  Duplicate of A016725.
 * https://oeis.org/A267651
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = 6 * b(n), where b is multiplicative: b(2^e) = 1, b(p^e) =
 *            p^e if p == 1 (mod 4), b(p^e) = p^e + 2*(p^e-1)/(p-1) if p == 3
 *            (mod 4)
 * Range:     i8 n <= 14, i16 n <= 57, i32 n <= 57, i64 n <= 57, i128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   factor_u64, ipow_u64_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_u64_idx.h"

static seq_t A016725_a(idx_t n) {
    if (n == 0) {
        return (seq_t)1;
    }

    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, primes, exps, &cnt);

    seq_t bvalue = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t p = primes[i];
        uint64_t e = exps[i];
        seq_t p_pow = ipow_u64_idx(p, e);

        seq_t component;
        if (p == 2ULL) {
            component = 1;
        } else if ((p & 3ULL) == 1ULL) {
            component = p_pow;
        } else {
            seq_t numer = p_pow - 1;
            seq_t denom = (seq_t)(p - 1);
            seq_t add   = numer / denom;
            component = p_pow + 2 * add;
        }
        bvalue = bvalue * component;
    }

    return bvalue * 6;
}

seq_t a(idx_t n) {
    return A016725_a(n);
}
