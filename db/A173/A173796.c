/*
 * A173796  Partial sums of A051489.
 * https://oeis.org/A173796
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n} A051489(j), where A051489(j) = j^(j+2) +
 *            (j+2)^j
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 14, u128 n <= 25,
 *            big any n
 * Validated: full, pass, 381 terms through n = 380 (2026-11-26)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/ipow_idx.h"

static seq_t A051489_a(idx_t n) {
    seq_t ns = (seq_t)n;
    seq_t n_plus_2 = ns + (seq_t)2;
    seq_t term1 = ipow_idx(ns, n + (idx_t)2);
    seq_t term2 = ipow_idx(n_plus_2, n);
    return term1 + term2;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t j;
    for (j = 0; j <= n; j++) {
        s += A051489_a(j);
    }
    return s;
}
