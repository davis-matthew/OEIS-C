/*
 * A285964  Positions of 0 in A285963; complement of A285965.
 * https://oeis.org/A285964
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285963, the Thue-Morse word
 *            A010060 with each "11" replaced by 0; found by a linear scan
 * Range:     u8 n <= 204, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline unsigned A285964_thue_bit(uint64_t k) {
    return (unsigned)(__builtin_popcountll(k - 1) & 1);
}

seq_t a(idx_t n) {
    uint64_t i = 1;
    uint64_t pos = 0;
    uint64_t zeros = 0;
    while (1) {
        unsigned b1 = A285964_thue_bit(i);
        unsigned out;
        if (b1 && A285964_thue_bit(i + 1)) {
            out = 0;
            i += 2;
        } else {
            out = b1;
            i++;
        }
        pos++;
        if (out == 0) {
            zeros++;
            if (zeros == (uint64_t)n) return (seq_t)pos;
        }
    }
}
