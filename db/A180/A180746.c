/*
 * A180746  Partial sums of A004144.
 * https://oeis.org/A180746
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A004144(i); computed by a search over
 *            integers with no prime factor of form 4k+1
 * Range:     u8 n <= 19, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A004144_is_nonhyp(seq_t m) {
    seq_t temp = m;
    while (temp % 2 == 0) {
        temp /= 2;
    }
    for (seq_t p = 3; p * p <= temp; p += 2) {
        if (temp % p == 0) {
            if (p % 4 == 1) {
                return false;
            }
            while (temp % p == 0) {
                temp /= p;
            }
        }
    }
    if (temp > 1 && temp % 4 == 1) {
        return false;
    }
    return true;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    seq_t m = 0;
    seq_t sum = 0;
    while (count < n) {
        m++;
        if (A004144_is_nonhyp(m)) {
            count++;
            sum += m;
        }
    }
    return sum;
}
