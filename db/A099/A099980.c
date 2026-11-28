/*
 * A099980  Bisection of A001358.
 * https://oeis.org/A099980
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A001358(2n+1), the (2n+1)-th semiprime; found by a search
 *            over integers counting those with bigomega = 2
 * Range:     u8 n <= 40, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A099980_is_semiprime(seq_t num) {
    int count = 0;
    seq_t temp = num;
    while (temp % 2 == 0) {
        count++;
        temp /= 2;
        if (count > 2) return false;
    }
    for (seq_t d = 3; d * d <= temp; d += 2) {
        while (temp % d == 0) {
            count++;
            temp /= d;
            if (count > 2) return false;
        }
    }
    if (temp > 1) count++;
    return count == 2;
}

seq_t a(idx_t n) {
    seq_t target = (seq_t)2 * (seq_t)n + 1;
    seq_t found = 0;
    for (seq_t c = 4; ; c++) {
        if (A099980_is_semiprime(c)) {
            found++;
            if (found == target) return c;
        }
    }
}
