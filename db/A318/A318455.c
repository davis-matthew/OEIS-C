/*
 * A318455  The 2-adic valuation of A318454(n).
 * https://oeis.org/A318455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = A005187(v), where v = A007814(n) is the 2-adic valuation
 *            of n; A005187(v) = Sum_{k>=0} floor(v/2^k)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t v = 0;
    uint64_t m = (uint64_t)n;
    if (m == 0) return 0;
    while ((m & 1) == 0) {
        v++;
        m >>= 1;
    }
    uint64_t result = 0;
    while (v > 0) {
        result += v;
        v >>= 1;
    }
    return (seq_t)result;
}
