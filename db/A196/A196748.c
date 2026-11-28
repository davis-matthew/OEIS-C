/*
 * A196748  Numbers k such that 3 and 5 do not divide swing(k) = A056040(k).
 * https://oeis.org/A196748
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   k is in the sequence iff floor(k/p^i) is even for all i>=1 and p
 *            in {3,5} (v_p(swing(k)) = #{i>=1: floor(k/p^i) odd}); base-3
 *            digits above the last are in {0,2}; enumerated in increasing
 *            order, filtered on base 5
 * Range:     u8 n <= 12, u16 n <= 89, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A196748_ok(uint64_t k, uint64_t p)
{
    uint64_t x = k / p;
    while (x) {
        if (x & 1U) return 0;
        x /= p;
    }
    return 1;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    for (uint64_t j = 0;; ++j) {
        uint64_t m = 0, pw = 1, b = j;
        while (b) {
            if (b & 1U) m += 2 * pw;
            pw *= 3;
            b >>= 1;
        }
        for (uint64_t r = 0; r < 3; ++r) {
            uint64_t k = 3 * m + r;
            if (A196748_ok(k, 3) && A196748_ok(k, 5)) {
                ++count;
                if (count == (uint64_t)n) return (seq_t)k;
            }
        }
    }
}
