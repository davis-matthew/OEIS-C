/*
 * A064176  Duplicate of A000379.
 * https://oeis.org/A064176
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A000379(n); search: n-th positive integer whose prime
 *            exponents' total popcount is even
 * Range:     i8 n <= 66, i16 n <= 66, i32 n <= 66, i64 n <= 66, i128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   popcount
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/popcount.h"

static bool A064176_in(uint64_t m) {
    if (m == 1) return true;

    uint64_t temp = m;
    int total_bits = 0;

    for (uint64_t p = 2; p * p <= temp; p++) {
        int e = 0;
        while (temp % p == 0) {
            e++;
            temp /= p;
        }
        if (e > 0) {
            total_bits += popcount((uint64_t)e);
        }
    }

    if (temp > 1) {
        total_bits += 1;
    }

    return total_bits % 2 == 0;
}

seq_t a(idx_t n) {
    seq_t count = 0;
    seq_t m = 0;

    while (count < (seq_t)n) {
        m++;
        if (A064176_in((uint64_t)m)) {
            count++;
        }
    }

    return m;
}
