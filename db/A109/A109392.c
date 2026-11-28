/*
 * A109392  Partial sums of A109391.
 * https://oeis.org/A109392
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} k^k * k*(k+1)/2, a(0) = 0
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 14, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/ipow_idx.h"

seq_t a(idx_t n) {
    seq_t sum = 0;
    idx_t k;
    for (k = 1; k <= n; k++) {
        seq_t kk = (seq_t)k;
        sum += ipow_idx(kk, k) * (kk * (kk + 1) / 2);
    }
    return sum;
}
