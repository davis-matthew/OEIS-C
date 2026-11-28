/*
 * A268232  Indices of 0's in A047999.
 * https://oeis.org/A268232
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m (offset 0) of the n-th zero in A047999, where
 *            A047999(m) = binomial(r,k) mod 2, r = row, k = column; found by
 *            a search over rows (row r has r+1 - 2^popcount(r) zeros) and
 *            then over columns
 * Range:     u8 n <= 143, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A268232_pc(uint64_t x) {
    int c = 0;
    while (x) { x &= x - 1; c++; }
    return c;
}

seq_t a(idx_t n) {
    uint64_t rem = (uint64_t)n;
    uint64_t r = 0;
    for (;; r++) {
        uint64_t ones = (uint64_t)1 << A268232_pc(r);
        uint64_t z = r + 1 - ones;
        if (rem <= z) break;
        rem -= z;
    }
    uint64_t k;
    for (k = 0; k <= r; k++) {
        if ((k & ~r) != 0) {
            rem--;
            if (rem == 0) break;
        }
    }
    return (seq_t)r * ((seq_t)r + 1) / 2 + (seq_t)k;
}
