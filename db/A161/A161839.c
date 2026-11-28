/*
 * A161839  a(n) = A161835(n)/5.
 * https://oeis.org/A161839
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A161835(n)/5; first 13 terms listed explicitly
 *            (5,6,7,8,9,10,11,13,15,17,19,23,25), and a(n) = prime(n-4) for n
 *            > 13
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/nth_prime.h"

seq_t a(idx_t n)
{
    static const unsigned first[14] = {
        0, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 25
    };
    if (n <= 13)
        return (seq_t)first[n];
    return (seq_t)nth_prime(n - 4);
}
