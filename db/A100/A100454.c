/*
 * A100454  a(n) = sum of n-th column in array in A100452.
 * https://oeis.org/A100454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} T(m,n), T(1,n)=n^2,
 *            T(m+1,n)=(n-m)*floor((T(m,n)-1)/(n-m))
 * Range:     u8 n <= 6, u16 n <= 42, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t k = (seq_t)n;
    seq_t val = k * k;
    seq_t sum = val;
    for (seq_t i = 1; i < k; ++i) {
        seq_t d = k - i;
        val = d * ((val - 1) / d);
        sum += val;
    }
    return sum;
}
