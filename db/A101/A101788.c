/*
 * A101788  a(n) = n - A101787(n).
 * https://oeis.org/A101788
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n - A101787(n), where A101787(n) = #{1<=i<=n : 4i-1 and
 *            8i-1 both prime}; computed by direct count
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    seq_t count = 0;
    for (idx_t i = 1; i <= n; ++i)
    {
        uint64_t p1 = 4ULL * (uint64_t)i - 1ULL;
        uint64_t p2 = 8ULL * (uint64_t)i - 1ULL;
        if (!(is_prime_u64(p1) && is_prime_u64(p2)))
            count++;
    }
    return count;
}
