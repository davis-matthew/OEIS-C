/*
 * A332560  a(n) = (n + A332558(n))!/(n-1)!.
 * https://oeis.org/A332560
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = (n+A332558(n))!/(n-1)! = n*(n+1)*...*(n+k), where k =
 *            A332558(n) is the smallest k with (n+k+1) | n*(n+1)*...*(n+k)
 *            (found by search)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 15, u64 n <= 56, u128 n <= 190,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A332558_k(uint64_t n)
{
    for (uint64_t k = 0;; ++k) {
        uint64_t M = n + k + 1;
        uint64_t prod = 1 % M;
        for (uint64_t i = 0; i <= k; ++i) {
            prod = (prod * ((n + i) % M)) % M;
            if (prod == 0) break;
        }
        if (prod == 0) return k;
    }
}

seq_t a(idx_t n)
{
    uint64_t k = A332558_k((uint64_t)n);
    seq_t r = 1;
    for (uint64_t i = 0; i <= k; ++i) {
        r = r * ((seq_t)n + (seq_t)i);
    }
    return r;
}
