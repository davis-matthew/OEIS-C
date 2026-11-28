/*
 * A131861  Numbers m such that A131851(m) > 0.
 * https://oeis.org/A131861
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 0 with A131851(m) > 0, where A131851(m) =
 *            (number of 1-bits of m at positions k == 0 mod 4) - (number at
 *            positions k == 2 mod 4); found by linear scan
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A131861_pc(uint64_t x)
{
    int c = 0;
    while (x) {
        x &= x - 1;
        ++c;
    }
    return c;
}

seq_t a(idx_t n)
{
    uint64_t m = 0;
    uint64_t cnt = 0;
    const uint64_t P = 0x1111111111111111ULL;
    const uint64_t N = 0x4444444444444444ULL;
    while (1) {
        ++m;
        if (A131861_pc(m & P) > A131861_pc(m & N)) {
            ++cnt;
            if (cnt == (uint64_t)n)
                return (seq_t)m;
        }
    }
}
