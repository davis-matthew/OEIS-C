/*
 * A062875  Records in A046112 (or A006339).
 * https://oeis.org/A062875
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 5^((prime(n)-1)/2), with integer division, so a(1) = 5^0
 *            = 1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 16, u128 n <= 29,
 *            big any n
 * Validated: full, pass, 416 terms through n = 416 (2026-11-26)
 * Helpers:   ipow_u64, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/nth_prime.h"
#include "../utils/ipow_u64.h"

seq_t a(idx_t n)
{
    uint64_t p = nth_prime(n);
    unsigned long long e = (unsigned long long)((p - 1) / 2);
    return ipow_u64((seq_t)5, e);
}
