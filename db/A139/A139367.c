/*
 * A139367  a(n) = A102700(n) - A102342(n).
 * https://oeis.org/A139367
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A102700(n) - A102342(n), where A102700 lists k with 10k+9
 *            prime and A102342 lists k with 10k+7 prime; each is found by a
 *            direct search
 * Range:     i8 n <= 88, i16 n <= 88, i32 n <= 88, i64 n <= 88, i128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"

static uint64_t nth_k_with_prime(uint64_t n, uint64_t start, uint64_t add)
{
    uint64_t found = 0;
    uint64_t k = start;
    for (;;) {
        if (is_prime_u64(10ULL * k + add)) {
            found++;
            if (found == n) return k;
        }
        k++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t hi = nth_k_with_prime((uint64_t)n, 1, 9);
    uint64_t lo = nth_k_with_prime((uint64_t)n, 0, 7);
    return (seq_t)hi - (seq_t)lo;
}
