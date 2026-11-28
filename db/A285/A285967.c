/*
 * A285967  Positions of 0 in A285966; complement of A285968.
 * https://oeis.org/A285967
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285966, the Thue-Morse word
 *            A010060 with each run 11 replaced by 1; computed by scanning the
 *            word
 * Range:     u8 n <= 153, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;     /* position in the transformed word */
    idx_t zeros = 0;
    int prev = 0;
    for (uint64_t i = 0; ; ++i) {
        int bit = __builtin_parityll(i);
        if (!(bit == 1 && prev == 1)) {
            ++pos;
            if (bit == 0) {
                ++zeros;
                if (zeros == n) {
                    return (seq_t)pos;
                }
            }
        }
        prev = bit;
    }
}
