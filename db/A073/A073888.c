/*
 * A073888  a(1) = 1, a(2) = 2; a(n+1) = a(n)^n/a(n-1).
 * https://oeis.org/A073888
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^A058798(n-1), where A058798(k) = k*A058798(k-1) -
 *            A058798(k-2), A058798(0) = 0, A058798(1) = 1
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 5, u64 n <= 5, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/pow2.h"

static idx_t A058798_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    idx_t prev2 = 0, prev1 = 1, cur = 1;
    for (idx_t i = 2; i <= n; ++i) {
        cur = i * prev1 - prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    idx_t e = A058798_a(n - 1);
    return pow2(e);
}
