/*
 * A254118  Permutation of natural numbers: a(n) = A249745(1+A254103(n)) - 1.
 * https://oeis.org/A254118
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A249745(1+A254103(n)) - 1, where A254103(0)=0,
 *            A254103(2n)=3*A254103(n)-1,
 *            A254103(2n+1)=floor(3*(1+A254103(n))/2), and A249745(k) = (1 +
 *            A064989(3k-1-(k mod 2)))/2
 * Range:     u8 n <= 31, u16 n <= 1023, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8191 terms through n = 8191 (2026-11-26)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A254118_prev_prime(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !is_prime((idx_t)q)) --q;
    return q;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;

    /* A254103(n) via bits of n, top bit first */
    int top = 63;
    while (top >= 0 && !((n >> top) & 1)) --top;
    uint64_t v = 0;
    for (int i = top; i >= 0; --i) {
        if ((n >> i) & 1) v = (3 * (v + 1)) / 2;
        else v = 3 * v - 1;
    }

    /* A249745(v+1) */
    uint64_t k = v + 1;
    uint64_t m = 3ULL * k - 1ULL - (k & 1ULL);

    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(m, pr, ex, &cnt);

    seq_t result = 1;
    for (size_t i = 0; i < cnt; ++i) {
        if (pr[i] == 2) continue;
        seq_t base = (seq_t)A254118_prev_prime(pr[i]);
        for (uint64_t j = 0; j < ex[i]; ++j)
            result *= base;
    }
    /* (result+1)/2 - 1 */
    return (result - 1) / 2;
}
