/*
 * A104773  A104772(A104772(n)).
 * https://oeis.org/A104773
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A104772(A104772(n)), where A104772(1)=1, A104772(2)=2;
 *            for odd n>2 A104772(n) = 2*A104772(n+1); for even n>=4
 *            A104772(n) = p*q with p<=q primes, p+q=n (Goldbach search,
 *            smallest p)
 * Range:     u8 n <= 11, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static seq_t A104772_gold(uint64_t m)
{
    for (uint64_t p = 2; p <= m / 2; ++p) {
        if (!is_prime_u64(p)) continue;
        if (is_prime_u64(m - p))
            return (seq_t)p * (seq_t)(m - p);
    }
    return 0;
}

static seq_t A104772_a(uint64_t n)
{
    if (n <= 2) return (seq_t)n;
    if (n & 1) return A104772_gold(n + 1) * 2;
    return A104772_gold(n);
}

seq_t a(idx_t n)
{
    seq_t m = A104772_a((uint64_t)n);
    return A104772_a((uint64_t)m);
}
