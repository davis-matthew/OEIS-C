/*
 * A161598  Numbers such that TITO(n) is not equal to n, where TITO(n) =
 *          A161594(n).
 * https://oeis.org/A161598
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k >= 1 with A161594(k) != k; computed by a search
 *            over k
 * Range:     u8 n <= 55, u16 n <= 8482, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64, ipow_idx, reverse_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"
#include "../utils/reverse_digits.h"

static inline seq_t A161594_seq_mul(seq_t x, seq_t y) {
    return x * y;
}

static seq_t A161594_a(idx_t n)
{
    uint64_t primes[64];
    uint64_t exponents[64];
    size_t cnt;

    factor_u64(n, primes, exponents, &cnt);

    seq_t prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        seq_t revp = reverse_digits((seq_t)primes[i]);
        seq_t pw   = ipow_idx(revp, (idx_t)exponents[i]);
        prod = A161594_seq_mul(prod, pw);
    }
    return reverse_digits(prod);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        ++m;
        if (m == 1) continue; /* TITO(1) = 1 */
        if (A161594_a(m) != (seq_t)m) ++count;
    }
    return (seq_t)m;
}
