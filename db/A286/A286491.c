/*
 * A286491  Positions of 0 in A286490; complement of A286492.
 * https://oeis.org/A286491
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A286490, the
 *            {0101->0}-transform of the Thue-Morse word; computed by scanning
 *            the transformed word
 * Range:     u8 n <= 142, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static inline int A286491_tm(idx_t i)
{
    idx_t v = i - 1;
    v ^= v >> 32;
    v ^= v >> 16;
    v ^= v >> 8;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (int)(v & 1U);
}

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t zeros = 0;
    idx_t orig = 1;

    while (1) {
        int b0 = A286491_tm(orig);
        int out;
        if (b0 == 0 && A286491_tm(orig + 1) == 1 &&
            A286491_tm(orig + 2) == 0 && A286491_tm(orig + 3) == 1) {
            out = 0;
            orig += 4;
        } else {
            out = b0;
            orig += 1;
        }
        ++pos;
        if (out == 0) {
            ++zeros;
            if (zeros == n)
                return (seq_t)pos;
        }
    }
}
