/*
 * A256993  a(1) = 0; for n > 1, a(n) = 1 + a(A256992(n)).
 * https://oeis.org/A256993
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = 1 + a(A256992(n)), computed by
 *            iterating A256992 until reaching 1
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A256992_f(idx_t k) {
    idx_t p = 0, t = k;
    while (t) { p += t & 1; t >>= 1; }
    return 2 * k - p;
}

static idx_t A256992_a(idx_t n) {
    idx_t k = n / 2;
    if (k < 1) k = 1;
    while (A256992_f(k) < n) k++;
    if (A256992_f(k) == n) return k;
    return n - (k - 1);
}

seq_t a(idx_t n) {
    seq_t steps = 0;
    while (n > 1) {
        n = A256992_a(n);
        steps++;
    }
    return steps;
}
