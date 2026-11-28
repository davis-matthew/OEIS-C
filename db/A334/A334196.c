/*
 * A334196  a(1) = 0, then after the first differences of A003434.
 * https://oeis.org/A334196
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 0; a(n) = A003434(n) - A003434(n-1) for n > 1, where
 *            A003434(n) is the number of iterations of phi needed to reach 1
 * Range:     i8 n <= 65537, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_u64.h"

static seq_t A003434_a(uint64_t n) {
    seq_t count = 0;
    uint64_t current = n;
    while (current > 1) {
        current = totient_u64(current);
        count++;
    }
    return count;
}

seq_t a(idx_t n) {
    if (n <= 1) return 0;
    return A003434_a((uint64_t)n) - A003434_a((uint64_t)n - 1);
}
