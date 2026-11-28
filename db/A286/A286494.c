/*
 * A286494  Positions of 0 in A286493; complement of A286495.
 * https://oeis.org/A286494
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A286493 (Thue-Morse word with
 *            each 1011 replaced by 0); computed by direct simulation
 * Range:     u8 n <= 170, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;   /* index in Thue-Morse word */
    idx_t out = 0;   /* output positions produced so far (1-based) */
    idx_t zeros = 0;

    while (1) {
        int bit;
        int step;
        if ((__builtin_parityll(pos) == 1) &&
            (__builtin_parityll(pos + 1) == 0) &&
            (__builtin_parityll(pos + 2) == 1) &&
            (__builtin_parityll(pos + 3) == 1)) {
            bit = 0;
            step = 4;
        } else {
            bit = __builtin_parityll(pos);
            step = 1;
        }
        out++;
        if (bit == 0) {
            zeros++;
            if (zeros == n)
                return (seq_t)out;
        }
        pos += step;
    }
}
