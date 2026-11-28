/*
 * A088524  Greatest twin prime that does not exceed n (starting at n=3).
 * https://oeis.org/A088524
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = the greatest twin prime ≤ n (starting at a(3)=3)
 * Range:     u8 n <= 268, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-20)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    /* Terms below the offset are unspecified; return 0 for safety */
    if (n < 3) return 0;

    for (idx_t p = n; ; --p) {
        if (is_prime(p)) {
            bool twin = false;
            /* check p-2 if it is non‑negative */
            if (p >= 5) twin = twin || is_prime(p - 2);
            /* check p+2 only if addition cannot overflow */
            if (p <= UINT64_MAX - 2) twin = twin || is_prime(p + 2);
            if (twin) return (seq_t)p;
        }
        /* stop once we reach the smallest possible twin prime */
        if (p == 3) break;
    }
    /* Should never be reached for n ≥ 3 with proper input */
    return 0;
}
