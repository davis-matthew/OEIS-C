/*
 * A138761  a(n) is the smallest member of A000522 divisible by 2^n, where
 *          A000522(m) = total number of arrangements of a set with m
 *          elements.
 * https://oeis.org/A138761
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000522(m), where m = A127014(n) is the least m with 2^n
 *            | A000522(m); A000522(m) = m*A000522(m-1)+1, A000522(0)=1. Found
 *            by a search over m
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 4, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: full, pass, 10 terms through n = 9 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t M = 1;
    for (idx_t i = 0; i < n; i++) {
        M = M * 2;
        if (M == 0) return 0; /* 2^n does not fit in seq_t */
    }
    seq_t r = (seq_t)1 % M;
    seq_t m = 0;
    while (r != 0) {
        m = m + 1;
        r = (m * r + 1) % M;
    }
    seq_t x = 1;
    for (seq_t i = 1; i <= m; i = i + 1) {
        x = i * x + 1;
    }
    return x;
}
