/*
 * A228518  a(n) is the least r > 1 for which the interval (r*n, r*(n+1))
 *          contains no terms of A050376 or a(n) = 0 if no such r exists.
 * https://oeis.org/A228518
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least r > 1 such that (r*n, r*(n+1)) contains no term of
 *            A050376 (p^(2^k), p prime), else 0; found by search over r
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/isqrt_u64.h"

/* x is a Fermi-Dirac prime: p^(2^k) */
static bool a228518_is_fdp(uint64_t x)
{
    if (x < 2) return false;
    for (;;) {
        if (is_prime_u64(x)) return true;
        uint64_t s = isqrt_u64(x);
        if (s * s != x) return false;
        x = s;
        if (x < 2) return false;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    const uint64_t N = (uint64_t)n;
    const uint64_t R_MAX = 1000;

    for (uint64_t r = 2; r <= R_MAX; ++r) {
        uint64_t lo = r * N + 1;
        uint64_t hi = r * (N + 1);   /* exclusive */
        bool found = false;
        for (uint64_t x = lo; x < hi; ++x) {
            if (a228518_is_fdp(x)) { found = true; break; }
        }
        if (!found) return (seq_t)r;
    }
    return (seq_t)0;
}
