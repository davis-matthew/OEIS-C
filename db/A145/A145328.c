/*
 * A145328  Partial sums of A007925, starting at n=1.
 * https://oeis.org/A145328
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} (k^(k+1) - (k+1)^k)
 * Range:     i8 n <= 3, i16 n <= 5, i32 n <= 8, i64 n <= 15, i128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/ipow_idx.h"

static seq_t A007925_a(idx_t n) {
    seq_t n_seq = (seq_t)n;
    seq_t term1 = ipow_idx(n_seq, n + 1);
    seq_t term2 = ipow_idx(n_seq + 1, n);
    return term1 - term2;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    for (idx_t k = 1; k <= n; k++) {
        s += A007925_a(k);
    }
    return s;
}
