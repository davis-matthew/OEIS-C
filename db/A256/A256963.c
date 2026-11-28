/*
 * A256963  Partial sums of A005210.
 * https://oeis.org/A256963
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} b(k), where b(k) = |b(k-1) + 2*b(k-2) - k|,
 *            b(1) = 1, b(2) = 1 (b = A005210)
 * Range:     u8 n <= 38, u16 n <= 622, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n < 1) return 0;
    seq_t p2 = 1;  /* b(k-2) */
    seq_t p1 = 1;  /* b(k-1) */
    seq_t sum = 1; /* partial sum through b(1) */
    if (n == 1) return sum;
    sum += p1;
    for (idx_t k = 3; k <= n; k++) {
        seq_t s = p1 + 2 * p2;
        seq_t kk = (seq_t)k;
        seq_t b = (s >= kk) ? (s - kk) : (kk - s);
        sum += b;
        p2 = p1;
        p1 = b;
    }
    return sum;
}
