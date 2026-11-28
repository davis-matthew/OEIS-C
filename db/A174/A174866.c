/*
 * A174866  Partial sums of A000419.
 * https://oeis.org/A174866
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A000419(i), where A000419 lists the numbers
 *            that are a sum of 3 but no fewer nonzero squares. Computed by a
 *            direct search
 * Range:     u8 n <= 12, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   is_square
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_square.h"

static bool A174866_two_sq(seq_t n) {
    seq_t temp = n;
    while (temp % 2 == 0) {
        temp /= 2;
    }
    for (seq_t p = 3; p * p <= temp; p += 2) {
        int count = 0;
        while (temp % p == 0) {
            count++;
            temp /= p;
        }
        if ((count & 1) && (p % 4 == 3)) {
            return false;
        }
    }
    if (temp > 1 && (temp % 4 == 3)) {
        return false;
    }
    return true;
}

static bool A174866_three_sq(seq_t n) {
    seq_t temp = n;
    while (temp % 4 == 0) {
        temp /= 4;
    }
    return (temp % 8) != 7;
}

seq_t a(idx_t n) {
    seq_t count = 0;
    seq_t candidate = 0;
    seq_t sum = 0;
    seq_t target = (seq_t)n;

    while (count < target) {
        candidate++;
        if (A174866_three_sq(candidate) &&
            !is_square(candidate) &&
            !A174866_two_sq(candidate)) {
            count++;
            sum += candidate;
        }
    }
    return sum;
}
