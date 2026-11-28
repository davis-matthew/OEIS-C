/*
 * A101044  Primes corresponding to A101043 (which is A101042 sorted).
 * https://oeis.org/A101044
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct value in order of first appearance in
 *            A020483(0), A020483(1), ... (A020483(m) = least prime p with
 *            p+2m prime); computed by scanning m upward
 * Range:     u8 n <= 49, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

static uint64_t A020483_least(uint64_t m)
{
    if (m == 0)
        return 2;
    uint64_t t = 2 * m;
    if (is_prime((idx_t)(2 + t)))
        return 2;
    for (uint64_t p = 3;; p += 2) {
        if (is_prime((idx_t)p) && is_prime((idx_t)(p + t)))
            return p;
    }
}

#define A101044_MAXT 4096
static uint64_t A101044_found[A101044_MAXT];
static idx_t A101044_cnt = 0;
static uint64_t A101044_next_m = 0;

seq_t a(idx_t n)
{
    while (A101044_cnt < n && A101044_cnt < A101044_MAXT) {
        uint64_t v = A020483_least(A101044_next_m++);
        bool seen = false;
        for (idx_t i = 0; i < A101044_cnt; i++) {
            if (A101044_found[i] == v) {
                seen = true;
                break;
            }
        }
        if (!seen)
            A101044_found[A101044_cnt++] = v;
    }
    return (seq_t)A101044_found[n - 1];
}
