/*
 * A194244  Partial sums of A194243.
 * https://oeis.org/A194244
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A194243(k), where A194243(k) = S_k + k -
 *            floor(sqrt(2)*k(k+1)/2) - 1 and S_k = Sum_{j=1..k}
 *            floor(sqrt(2)*j)
 * Range:     u8 n <= 4, u16 n <= 18, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    seq_t S = 0, total = 0;
    for (idx_t i = 1; i <= n; ++i) {
        seq_t k = (seq_t)i;
        S += isqrt_seq((seq_t)2 * k * k);
        seq_t T = k * (k + 1) / 2;
        seq_t f = isqrt_seq((seq_t)2 * T * T);
        total += S + k - f - 1;
    }
    return total;
}
