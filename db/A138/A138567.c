/*
 * A138567  Variant of A082467 if we regard 1 as a prime.
 * https://oeis.org/A138567
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>0 such that n-k and n+k are both prime, counting
 *            1 as prime (a(1)=0); found by search
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 98 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime.h"

static bool A138567_pr(idx_t x)
{
    return x == 1 || is_prime(x);
}

seq_t a(idx_t n)
{
    if (n < 2)
        return 0;
    for (idx_t k = 1; k < n; ++k) {
        if (A138567_pr(n - k) && A138567_pr(n + k))
            return (seq_t)k;
    }
    return 0;
}
