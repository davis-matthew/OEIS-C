/*
 * A078163  a(n) = A051201(n^2).
 * https://oeis.org/A078163
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A051201(n^2) = Sum_{i=1..n} floor(n^2/i) + (n-1)*n/2
 * Range:     u8 n <= 8, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t sum = 0;
    if (n < 4294967296ULL) {
        uint64_t N = (uint64_t)n * (uint64_t)n;
        for (uint64_t i = 1; i <= (uint64_t)n; ++i) {
            sum += (seq_t)(N / i);
        }
    } else {
        seq_t N = (seq_t)n * (seq_t)n;
        for (idx_t i = 1; i <= n; ++i) {
            sum += N / (seq_t)i;
        }
    }
    seq_t t = (seq_t)(n - 1);
    sum += t * ((seq_t)n) / 2;
    return sum;
}
