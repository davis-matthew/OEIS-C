/*
 * A286050  Positions of 0 in A286049; complement of A286051.
 * https://oeis.org/A286050
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A286049, where A286049 is
 *            A010060 with each block 100 replaced by 0 (computed by direct
 *            scan)
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A286050_tm(uint64_t x)
{
    int r = 0;
    while (x) {
        r ^= 1;
        x &= x - 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t i = 0;
    uint64_t pos = 0;
    uint64_t cnt = 0;
    for (;;) {
        int t = A286050_tm(i);
        int out;
        if (t == 1 && A286050_tm(i + 1) == 0 && A286050_tm(i + 2) == 0) {
            out = 0;
            i += 3;
        } else {
            out = t;
            i++;
        }
        pos++;
        if (!out) {
            cnt++;
            if (cnt == (uint64_t)n)
                return (seq_t)pos;
        }
    }
}
