/*
 * A179899  Integers of the form A179896(n)/A141468(n+1).
 * https://oeis.org/A179899
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = 3*(k-1)/2 where k is the n-th odd nonprime (1, 9, 15, 21,
 *            25, ...); the quotient A179896/A141468 is an integer exactly
 *            when k is odd. Found by a search with a primality test
 * Range:     u8 n <= 48, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t count = 0;
    idx_t m = 1;
    for (;; m += 2) {
        if (m == 1 || !is_prime(m)) {
            count++;
            if (count == n) break;
        }
    }
    return (seq_t)3 * (seq_t)((m - 1) / 2);
}
