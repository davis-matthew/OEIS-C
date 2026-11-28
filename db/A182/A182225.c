/*
 * A182225  Numbers m such that the sum of their divisors smaller than
 *          A033880(m) is greater than A033880(m).
 * https://oeis.org/A182225
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m (search) with sigma-sum of divisors d < A033880(m)
 *            exceeding A033880(m), where A033880(m)=sigma(m)-2m
 * Range:     u8 n <= 17, u16 n <= 3667, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A182225_test(seq_t m) {
    seq_t sum = 1 + m;
    for (seq_t i = 2; i * i <= m; i++) {
        if (m % i == 0) {
            sum += i;
            if (i != m / i) sum += m / i;
        }
    }
    if (sum <= 2 * m) return false;
    seq_t d = sum - 2 * m;
    seq_t s = 0;
    if (1 < d) s += 1;
    for (seq_t i = 2; i * i <= m; i++) {
        if (m % i == 0) {
            if (i < d) s += i;
            seq_t j = m / i;
            if (j != i && j < d) s += j;
        }
    }
    return s > d;
}

seq_t a(idx_t n) {
    static idx_t cn = 0;
    static seq_t cm = 0;
    if (cn == 0 || n < cn) {
        cn = 0;
        cm = 11;
    }
    while (cn < n) {
        cm++;
        if (A182225_test(cm)) cn++;
    }
    return cm;
}
