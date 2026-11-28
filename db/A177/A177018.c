/*
 * A177018  a(n) is the smallest integer >= a(n-1) such that a(n) + A067076(n)
 *          + n-1 is an odd prime.
 * https://oeis.org/A177018
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m >= a(n-1) (a(0)=0) with m + A067076(n) + n-1 an
 *            odd prime; computed by iterative search
 * Range:     u8 n <= 53, u16 n <= 6541, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    seq_t cur = 0;      /* a(i) */
    seq_t k = 0;        /* A067076(i) */
    for (idx_t i = 1; i <= n; i++) {
        if (i > 1) {
            k++;
            while (!is_prime_u64((uint64_t)(k * 2 + 3))) k++;
        }
        seq_t base = k + (seq_t)(i - 1);
        for (;;) {
            seq_t s = cur + base;
            if (s >= 3 && is_prime_u64((uint64_t)s)) break;
            cur++;
        }
    }
    return cur;
}
