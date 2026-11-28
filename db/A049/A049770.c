/*
 * A049770  a(n) = Sum_{k=1..n} T(n,k), array T as in A049769.
 * https://oeis.org/A049770
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} ((k^3 mod n) + (n^3 mod k))
 * Range:     u8 n <= 18, u16 n <= 298, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t N = (seq_t)n;
    seq_t sum = 0;
    for (idx_t i = 1; i <= n; i++) {
        seq_t k = (seq_t)i;
        seq_t x = (((k * k) % N) * k) % N;
        seq_t y = (((N * N) % k) * N) % k;
        sum += x + y;
    }
    return sum;
}
