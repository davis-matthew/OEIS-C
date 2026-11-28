/*
 * A187882  Terms of A186102 for which A186102(n) > n + prime(n).
 * https://oeis.org/A187882
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term of A186102(m) (taken in order of m) with
 *            A186102(m) > m + prime(m); found by search
 * Range:     u8 n <= 6, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t A187882_first_prime_cong(uint64_t m, uint64_t p)
{
    uint64_t r = m % p;
    uint64_t c = (r == 0) ? p : r;
    while (!is_prime_u64(c)) c += p;
    return c;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    uint64_t p = 1;
    for (;;) {
        m++;
        do { p++; } while (!is_prime_u64(p));
        uint64_t v = A187882_first_prime_cong(m, p);
        if (v > m + p) {
            count++;
            if (count == (uint64_t)n) return (seq_t)v;
        }
    }
}
