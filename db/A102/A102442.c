/*
 * A102442  Number of iterations needed to transform n by A102440 into a
 *          3-smooth number.
 * https://oeis.org/A102442
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of iterations of A102440 (replace each prime
 *            factor p>3 by the greatest semiprime < p) needed to reach a
 *            3-smooth number, starting from n; computed by direct iteration
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static bool A102442_is_semiprime(uint64_t x)
{
    for (uint64_t d = 2; d * d <= x; ++d) {
        if (x % d == 0)
            return is_prime_u64(x / d);
    }
    return false;
}

static uint64_t A102442_lsp(uint64_t p)
{
    for (uint64_t x = p - 1; x >= 4; --x) {
        if (A102442_is_semiprime(x))
            return x;
    }
    return 0;
}

static uint64_t A102442_step(uint64_t nn)
{
    uint64_t result = 1;
    for (uint64_t d = 2; d * d <= nn; ++d) {
        if (nn % d == 0) {
            uint64_t f = (d <= 3) ? d : A102442_lsp(d);
            while (nn % d == 0) {
                nn /= d;
                result *= f;
            }
        }
    }
    if (nn > 1)
        result *= (nn <= 3) ? nn : A102442_lsp(nn);
    return result;
}

static bool A102442_smooth3(uint64_t m)
{
    while (m % 2 == 0) m /= 2;
    while (m % 3 == 0) m /= 3;
    return m == 1;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t count = 0;
    while (!A102442_smooth3(m)) {
        m = A102442_step(m);
        ++count;
    }
    return (seq_t)count;
}
