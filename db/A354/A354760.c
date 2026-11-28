/*
 * A354760  a(0) = 0; for n >= 1, a(n) = a(n - A054055(n)) + 1.
 * https://oeis.org/A354760
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(0) = 0; a(n) = a(n - A054055(n)) + 1 for n >= 1, where
 *            A054055(n) is the largest decimal digit of n (computed by
 *            iterating the map k -> k - maxdigit(k) until 0)
 * Range:     u8 n <= 76, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A354760_maxdigit(idx_t n) {
    idx_t m = 0;
    while (n != 0u) {
        idx_t d = n % 10u;
        if (d > m)
            m = d;
        n /= 10u;
    }
    return m;
}

seq_t a(idx_t n) {
    idx_t steps = 0;
    while (n != 0u) {
        n -= A354760_maxdigit(n);
        steps++;
    }
    return (seq_t)steps;
}
