/*
 * A137658  Values of i from A137657.
 * https://oeis.org/A137658
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A137657(n) - 7)/24, where A137657 lists the primes
 *            168k+31; computed by linear search, a(n) = 7k+1 for the n-th
 *            prime 168k+31
 * Range:     u8 n <= 2, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_seq.h"

seq_t a(idx_t n)
{
    if (n == 0) abort();
    idx_t count = 0;
    for (seq_t k = 0; ; ++k) {
        seq_t p = (seq_t)168 * k + (seq_t)31;
        if (is_prime_seq(p)) {
            ++count;
            if (count == n) return (seq_t)7 * k + (seq_t)1;
        }
    }
}
