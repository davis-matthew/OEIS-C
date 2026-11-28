/*
 * A319688  Sum of digits when n is represented in phitorial (A001088) base.
 * https://oeis.org/A319688
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = sum of digits of n in the mixed radix phi(3), phi(4),
 *            ...; i.e. for i = 3, 4, ... take n mod phi(i), then n ->
 *            floor(n/phi(i)), until n = 0
 * Range:     u8 n <= 18432, u16 n <= 18432, u32 n <= 18432, u64 n <= 18432,
 *            u128 n <= 18432, big any n
 * Validated: full, pass, 18433 terms through n = 18432 (2026-11-26)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_u64.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t sum = 0;
    uint64_t i = 3;
    while (m > 0) {
        uint64_t p = totient_u64(i);
        sum += m % p;
        m /= p;
        i++;
    }
    return (seq_t)sum;
}
