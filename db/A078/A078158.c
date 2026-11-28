/*
 * A078158  a(n) = A078153(2^n).
 * https://oeis.org/A078158
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A078153(2^n) = (sum of distinct floor(2^n/j), j=1..2^n) -
 *            sigma(2^n), where sigma(2^n) = 2^(n+1) - 1
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 28, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    seq_t N = 1;
    for (idx_t i = 0; i < n; ++i) N *= 2;

    /* t = floor(sqrt(N)) by binary search */
    idx_t lo = 0, hi = (idx_t)1 << (n / 2 + 1);
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if ((seq_t)mid * (seq_t)mid <= N) lo = mid;
        else hi = mid - 1;
    }
    idx_t t = lo;

    seq_t sum = 0;
    for (idx_t k = 1; k <= t; ++k) {
        sum += N / (seq_t)k + (seq_t)k;
    }
    if (N / (seq_t)t == (seq_t)t) sum -= (seq_t)t;

    seq_t sigma = N * 2 - 1;
    return sum - sigma;
}
