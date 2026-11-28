/*
 * A093316  a(n) = A085653(n) - n.
 * https://oeis.org/A093316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A085653(n) - n, where A085653(n) is the smallest m > n
 *            with mu(m) = mu(n) (found by search)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mobius_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mobius_idx.h"

static idx_t A085653_a(idx_t n) {
    int mu_n = mobius_idx(n);
    idx_t m = n + 1;
    while (1) {
        if (mobius_idx(m) == mu_n) return m;
        ++m;
    }
}

seq_t a(idx_t n) {
    return (seq_t)(A085653_a(n) - n);
}
