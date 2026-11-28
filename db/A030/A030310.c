/*
 * A030310  Position of n-th 1 in A030308.
 * https://oeis.org/A030310
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based, as in A030308) of the n-th 1 in
 *            A030308; found by scanning rows m = 1,2,... (binary of m
 *            reversed) and counting 1-bits
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline idx_t A030310_bitlen(idx_t x) {
    idx_t len = 0;
    while (x) { x >>= 1; ++len; }
    return len ? len : 1;
}

static inline idx_t A030310_pop(idx_t x) {
    idx_t c = 0;
    while (x) { c += x & 1; x >>= 1; }
    return c;
}

seq_t a(idx_t n) {
    idx_t cum = 1;   /* elements before row m (row 0 has length 1) */
    idx_t ones = 0;  /* ones before row m */
    idx_t m = 0;
    for (;;) {
        ++m;
        idx_t len = A030310_bitlen(m);
        idx_t pc = A030310_pop(m);
        if (ones + pc >= n) {
            idx_t k = n - ones;  /* k-th one in this row, k >= 1 */
            idx_t j = 0;
            idx_t x = m;
            for (;;) {
                if (x & 1) {
                    if (--k == 0) break;
                }
                x >>= 1;
                ++j;
            }
            return (seq_t)cum + (seq_t)j;
        }
        ones += pc;
        cum += len;
    }
}
