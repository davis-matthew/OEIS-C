/*
 * A175540  a(n) = A067076(n) + n.
 * https://oeis.org/A175540
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A067076(n) + n, where A067076(n) is the n-th k >= 0 with
 *            2k+3 prime (found by search)
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t count = 0;
    uint64_t k = 0;
    while (1) {
        if (is_prime_u64(2 * k + 3)) {
            ++count;
            if (count == (uint64_t)n) {
                return (seq_t)k + (seq_t)n;
            }
        }
        ++k;
    }
}
