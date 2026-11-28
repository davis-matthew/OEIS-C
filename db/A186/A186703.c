/*
 * A186703  Balanced ternary non-Harshad numbers.
 * https://oeis.org/A186703
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) is the n-th integer that is not divisible by the sum of its
 *            balanced ternary digits (unless the digit sum is 0). The value
 *            is found by brute‑force scan
 * Range:     u8 n <= 83, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 8611
 * Validated: full, timeout, 8611 terms through n = 8611 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

static int bal_sum(seq_t value) {
    seq_t n = value;
    int sum = 0;
    while (n > 0) {
        seq_t r = n % 3;
        n = n / 3;
        if (r == 2) {          /* balanced ternary digit -1 */
            sum += -1;
            n += 1;            /* carry to next higher digit */
        } else {
            sum += (int)r;     /* digit 0 or 1 */
        }
    }
    return sum;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    seq_t m = 1;
    while (1) {
        int s = bal_sum(m);
        if (s == 0 || m % (seq_t)(s > 0 ? s : -s) != 0) {
            ++count;
            if (count == n) return m;
        }
        ++m;
    }
}
