/*
 * A154787  a(n) = A061357(n)*n = A154786(n)/2.
 * https://oeis.org/A154787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n * A061357(n), where A061357(n) = #{0<k<n : n-k and n+k
 *            both prime} (direct count)
 * Range:     u8 n <= 38, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime.h"

static seq_t A061357_a(idx_t n)
{
    if (n == 0)
        return 0;

    seq_t count = 0;
    for (idx_t k = 1; k < n; ++k) {
        if (is_prime(n - k) && is_prime(n + k))
            ++count;
    }
    return count;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    return (seq_t)n * A061357_a(n);
}
