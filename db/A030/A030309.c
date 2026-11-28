/*
 * A030309  Position of n-th 0 in A030308.
 * https://oeis.org/A030309
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index (0-based) of the n-th 0 in A030308, the
 *            concatenation of the reversed binary expansions of 0,1,2,...;
 *            computed by walking the rows and counting zeros
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline idx_t A030309_bitlen(uint64_t x) {
    idx_t len = 0;
    while (x) { x >>= 1; ++len; }
    return len ? len : 1;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)0;
    idx_t zeros = 1;   /* zeros so far (row 0 contributes one zero) */
    idx_t pos = 1;     /* start index of row m in A030308 */
    uint64_t m = 1;
    while (1) {
        idx_t len = A030309_bitlen(m);
        idx_t ones = 0;
        uint64_t t = m;
        while (t) { ones += (t & 1); t >>= 1; }
        idx_t z = len - ones;
        if (zeros + z >= n) {
            idx_t j = n - zeros;
            for (idx_t k = 0; k < len; ++k) {
                if (((m >> k) & 1) == 0) {
                    if (--j == 0) return (seq_t)(pos + k);
                }
            }
        }
        zeros += z;
        pos += len;
        ++m;
    }
}
