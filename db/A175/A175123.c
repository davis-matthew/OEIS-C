/*
 * A175123  a(n) = (A175122(n+1) - A175122(n))/2.
 * https://oeis.org/A175123
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A175122(n+1) - A175122(n))/2, where A175122(1)=3 and
 *            A175122(k) is the smallest prime > A175122(k-1) with
 *            half-difference composite; computed by direct search
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 98 (2026-11-21)
 * Helpers:   is_prime_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t prev = 3;
    uint64_t m = 0;
    for (idx_t i = 0; i < n; i++) {
        uint64_t cand = prev;
        for (;;) {
            cand = next_prime(cand);
            m = (cand - prev) / 2;
            if (m > 1 && !is_prime_u64(m)) break;
        }
        prev = cand;
    }
    return (seq_t)m;
}
