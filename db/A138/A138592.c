/*
 * A138592  Sums of 4 or more consecutive nonnegative integers.
 * https://oeis.org/A138592
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 n <= 188, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 9725
 * Validated: full, timeout, 9725 terms through n = 9725 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Sequence A138592: sums of 4 or more consecutive nonnegative integers.
   The function enumerates all such sums and returns the n-th smallest
   distinct value using only integer arithmetic. */
#include <stdint.h>
#include <stdbool.h>

static bool is_sum_of_consecutive(seq_t N) {
    for (idx_t k = 4; ; ++k) {
        seq_t C = (seq_t)k * (k - 1) / 2;      // base sum for length k
        if (C > N) break;
        seq_t diff = N - C;
        if (diff % (seq_t)k == 0) return true;
    }
    return false;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;   // undefined for offset 1, but safe return
    idx_t count = 0;
    seq_t num = 0;
    for (num = 0; ; ++num) {
        if (num < 6) continue;   // first representable sum is 6
        if (is_sum_of_consecutive(num)) {
            ++count;
            if (count == n) return num;
        }
    }
}
