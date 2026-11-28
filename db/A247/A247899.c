/*
 * A247899  First differences of A247679.
 * https://oeis.org/A247899
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A247679(n+1) - A247679(n), where A247679 lists the
 *            composite numbers congruent to 17 mod 18 (found by search)
 * Range:     u8 n <= 4, u16 n <= 2546, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    idx_t count = 0;
    idx_t k = 1;
    seq_t prev = 0;

    for (;;) {
        seq_t val = (seq_t)18 * (seq_t)k + (seq_t)17;
        if (!is_prime((idx_t)val)) {
            count++;
            if (count == n) {
                prev = val;
            } else if (count == n + 1) {
                return val - prev;
            }
        }
        k++;
    }
    return 0;
}
