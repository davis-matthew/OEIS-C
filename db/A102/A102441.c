/*
 * A102441  a(n) = A102440(A102440(n)).
 * https://oeis.org/A102441
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = A102440(A102440(n)); A102440 is multiplicative, replacing
 *            each prime factor p>3 by the greatest semiprime < p
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static bool A102441_is_semiprime(uint64_t x)
{
    for (uint64_t d = 2; d * d <= x; ++d) {
        if (x % d == 0) {
            uint64_t y = x / d;
            return is_prime_u64(d) && is_prime_u64(y);
        }
    }
    return false;
}

static uint64_t A102441_lsp(uint64_t p)
{
    for (uint64_t x = p - 1; x >= 4; --x) {
        if (A102441_is_semiprime(x))
            return x;
    }
    return 0;
}

static uint64_t A102441_inner(uint64_t nn)
{
    if (nn <= 1)
        return 1;
    uint64_t result = 1;
    for (uint64_t d = 2; d * d <= nn; ++d) {
        if (nn % d == 0) {
            uint64_t e = 0;
            while (nn % d == 0) {
                ++e;
                nn /= d;
            }
            uint64_t f = (d <= 3) ? d : A102441_lsp(d);
            for (uint64_t i = 0; i < e; ++i)
                result *= f;
        }
    }
    if (nn > 1) {
        uint64_t f = (nn <= 3) ? nn : A102441_lsp(nn);
        result *= f;
    }
    return result;
}

seq_t a(idx_t n)
{
    uint64_t m = A102441_inner((uint64_t)n);
    return (seq_t)A102441_inner(m);
}
