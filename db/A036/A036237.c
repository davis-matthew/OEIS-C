/*
 * A036237  Duplicate of A015948.
 * https://oeis.org/A036237
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = smallest k >= n+1 such that k | (2^k + (n+1)); computed
 *            by direct search (duplicate of A015948)
 * Range:     i8 n <= 21, i16 n <= 23, i32 n <= 23, i64 n <= 23, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/powmod.h"

static seq_t A015948_a(idx_t n)
{
    seq_t start = (seq_t)n + 1;
    for (seq_t k = start; ; ++k) {
        seq_t p2  = powmod((seq_t)2, (uint64_t)k, k);
        seq_t sum = p2 + ((seq_t)n + 1);
        if (sum >= k) sum -= k;
        if (sum == 0) return k;
    }
}

seq_t a(idx_t n)
{
    return A015948_a(n);
}
