/*
 * A169915  Numbers k such that 2*k+A067076(k) is prime.
 * https://oeis.org/A169915
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that 2*k + A067076(k) is prime, where
 *            A067076(k) = k-th m >= 0 with 2*m+3 prime; computed by search
 * Range:     u8 n <= 45, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t cur = 0;      /* next candidate m for A067076 */
    uint64_t mk = 0;       /* A067076(k) */
    idx_t count = 0;
    uint64_t k = 0;
    while (1) {
        ++k;
        uint64_t cand;
        do {
            cand = cur++;
        } while (!is_prime_u64(2 * cand + 3));
        mk = cand;
        if (is_prime_u64(2 * k + mk)) {
            ++count;
            if (count == n) return (seq_t)k;
        }
    }
}
