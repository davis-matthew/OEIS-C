/*
 * A285728  a(1) = 0; for n > 1, if n is even, then a(n) =
 *          A252463(A000265(n)), otherwise a(n) = a(A064989(n)).
 * https://oeis.org/A285728
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, if n is even, a(n) = A252463(A000265(n)),
 *            otherwise a(n) = a(A064989(n))
 * Range:     u8 n <= 525, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t A064989_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p)
        if (is_prime((idx_t)p)) return p;
}

/* A064989 on native integers (value <= n, so it always fits) */
static uint64_t A064989_u64(uint64_t n)
{
    while ((n & 1u) == 0u && n > 0) n >>= 1;  /* powers of 2 map to 1 */
    uint64_t result = 1;
    uint64_t m = n;
    for (uint64_t p = 3; p <= m / p; p += 2)
    {
        if (m % p == 0)
        {
            uint64_t q = A064989_prev_prime(p);
            while (m % p == 0)
            {
                m /= p;
                result *= q;
            }
        }
    }
    if (m > 1)
        result *= A064989_prev_prime(m);
    return result;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 1) return (seq_t)0;
    while ((m & 1u) == 1u && m > 1)
        m = A064989_u64(m);
    /* m is even here: a = A252463(odd part of m) = A064989(odd part) */
    while ((m & 1u) == 0u)
        m >>= 1;
    if (m == 1) return (seq_t)1;
    return (seq_t)A064989_u64(m);
}
