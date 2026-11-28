/*
 * A119447  Leading diagonal of triangle A119446.
 * https://oeis.org/A119447
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A119446(n,n): start with prime(n), then for d = n-1 down
 *            to 1 set t = d*floor((t-1)/d)
 * Range:     u8 n <= 54, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/nth_prime.h"

seq_t a(idx_t n)
{
    seq_t cur = (seq_t)nth_prime(n);
    for (idx_t d = n - 1; d >= 1; d--) {
        seq_t dd = (seq_t)d;
        cur = dd * ((cur - 1) / dd);
    }
    return cur;
}
