/*
 * A196747  Numbers n such that 3 does not divide swing(n) = A056040(n).
 * https://oeis.org/A196747
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 0 (k = 0, 1, 2, ...) with v_3(swing(k)) = 0,
 *            where swing(k) = A056040(k) = k!/(floor(k/2)!)^2; found by a
 *            search that tests v_3 with Legendre's formula
 * Range:     u8 n <= 48, u16 n <= 1536, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A196747_ok(uint64_t k)
{
    uint64_t m = k / 2;
    uint64_t q = 3;
    for (;;) {
        uint64_t t = k / q - 2 * (m / q);
        if (t != 0)
            return 0;
        if (q > k / 3)
            break;
        q *= 3;
    }
    return 1;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    for (;; ++k) {
        if (A196747_ok(k)) {
            ++count;
            if (count == (uint64_t)n)
                return (seq_t)k;
        }
    }
}
