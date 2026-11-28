/*
 * A121560  Lengths of blocks of zeros in sequence A121559.
 * https://oeis.org/A121560
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (position of (n+1)-th 1 in A121559) - (position of n-th
 *            1) - 1; computed by direct search/iteration
 * Range:     u8 n <= 2782, u16 n <= 2782, u32 n <= 2782, u64 n <= 2782,
 *            u128 n <= 2782, big any n
 * Validated: full, pass, 2782 terms through n = 2782 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime.h"

static int A121559_a(idx_t n)
{
    idx_t r = n;
    while (r > 1) {
        idx_t p = r;
        while (!is_prime(p)) {
            p--;
        }
        r -= p;
    }
    return (int)r;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t prev = 0;
    idx_t m = 1;
    for (;; m++) {
        if (A121559_a(m) == 1) {
            count++;
            if (count == n + 1) {
                return (seq_t)(m - prev - 1);
            }
            prev = m;
        }
    }
}
