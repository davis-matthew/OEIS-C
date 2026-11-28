/*
 * A112233  A112231(n) + A112232(n).
 * https://oeis.org/A112233
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A112231(n) + A112232(n), where A112231(n) is the least m
 *            with m + pi(m) >= n and A112232(n) is the least m with m +
 *            (number of composites <= m) >= n; computed by a linear scan
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static idx_t A112231_first(idx_t n)
{
    idx_t m = 1, count = 1;           /* 1 is not prime: counts once */
    while (count < n) {
        ++m;
        count += is_prime_u64((uint64_t)m) ? 2 : 1;
    }
    return m;
}

static idx_t A112232_first(idx_t n)
{
    idx_t m = 1, count = 1;           /* 1 counts once */
    while (count < n) {
        ++m;
        count += is_prime_u64((uint64_t)m) ? 1 : 2;
    }
    return m;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    return (seq_t)A112231_first(n) + (seq_t)A112232_first(n);
}
