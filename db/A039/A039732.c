/*
 * A039732  a(n) = s(n+1)/2, s=A039731.
 * https://oeis.org/A039732
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (p - nextprime(floor(p/2)))/2, where p = prime(n+2); i.e.
 *            a(n) = A039731(n+2)/2 (checked against the listed terms)
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   next_prime, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/nth_prime.h"

seq_t a(idx_t n)
{
    uint64_t p = nth_prime((idx_t)(n + 2));
    uint64_t q = next_prime(p / 2);
    return (seq_t)((p - q) / 2);
}
