/*
 * A209285  a(n) is difference of indices of terms = 6 in A187824.
 * https://oeis.org/A209285
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = m(n+1) - m(n), where m(1) < m(2) < ... are the indices
 *            with A187824(m) = 6. The condition depends only on k mod 420, so
 *            the code finds the hits in one period and extends them
 *            periodically
 * Range:     u8 n <= 93, u16 n <= 93, u32 n <= 93, u64 n <= 93, u128 n <= 93,
 *            big any n
 * Validated: partial, pass, 93 terms through n = 93 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A209285_ok(uint64_t n) {
    for (uint64_t k = 1; k <= 6; ++k) {
        uint64_t r = n % k;
        if (!(r == 0 || r == 1 || r == k - 1)) return 0;
    }
    uint64_t r = n % 7;
    if (r == 0 || r == 1 || r == 6) return 0;
    return 1;
}

static uint64_t A209285_h[420];
static uint64_t A209285_c = 0;

static uint64_t A209285_H(uint64_t j) {
    return A209285_h[j % A209285_c] + 420ULL * (j / A209285_c);
}

seq_t a(idx_t n) {
    if (A209285_c == 0) {
        uint64_t c = 0;
        for (uint64_t x = 2; x < 422; ++x)
            if (A209285_ok(x)) A209285_h[c++] = x;
        A209285_c = c;
    }
    uint64_t j = (uint64_t)n - 1;
    return (seq_t)(A209285_H(j + 1) - A209285_H(j));
}
