/*
 * A137222  Partial sums of A087429.
 * https://oeis.org/A137222
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=1..n} A087429(k), where A087429(k) = 1 if gpf(k) <
 *            gpf(k+1) else 0, gpf(1)=1
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   largest_prime_factor
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/largest_prime_factor.h"

seq_t a(idx_t n)
{
    seq_t sum = 0;
    uint64_t gpf_k = 1; /* gpf(1) = 1 */
    for (idx_t k = 1; k <= n; k++) {
        uint64_t gpf_next = largest_prime_factor((uint64_t)k + 1);
        if (gpf_k < gpf_next)
            sum++;
        gpf_k = gpf_next;
    }
    return sum;
}
