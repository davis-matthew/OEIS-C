/*
 * A163963  First differences of A080735.
 * https://oeis.org/A163963
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   first differences of A080735 (x -> 2x if x prime, x + 1 otherwise, from 1):
 *            a(n) = x if x is prime, else 1 (x = A080735(n); exact)
 * Range:     u8 n <= 21, u16 n <= 87, u32 n <= 347, u64 n <= 1277,
 *            u128 n <= 4821, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-25)
 * Helpers:   bignum_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum_prime.h"

seq_t a(idx_t n)
{
    static bn x = {0}, d = {0};
    static uint64_t at = 0;                 /* d = a(at), x = A080735(at+1) */
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); at = 0; }
    while (at < (uint64_t)n) {
        if (bn_isprime(&x)) bn_copy(&d, &x); else bn_set_u64(&d, 1);
        bn_add(&x, &x, &d);
        at++;
    }
    return bn_to_seq(&d);
}
