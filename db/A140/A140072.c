/*
 * A140072  Values of x in A033205.
 * https://oeis.org/A140072
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = x where A033205(n) = x^2 + 5*y^2, x >= 0, y >= 0; found
 *            by scanning primes (5 or ≡ 1,9 mod 20) and searching y
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   is_prime_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"
#include "../utils/isqrt_u64.h"

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t p = 5;
    for (;; p += 2) {
        if (!(p == 5 || p % 20 == 1 || p % 20 == 9))
            continue;
        if (!is_prime_u64(p))
            continue;
        if (++cnt == (uint64_t)n)
            break;
    }
    for (uint64_t y = 0; 5 * y * y <= p; y++) {
        uint64_t r = p - 5 * y * y;
        uint64_t x = isqrt_u64(r);
        if (x * x == r)
            return (seq_t)x;
    }
    return 0;
}
