/*
 * A205401  Least h such that n divides the h-th difference between distinct
 *          numbers quarter-squares; the differences are ordered as in
 *          A205400.
 * https://oeis.org/A205401
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least h such that n | (s(i)-s(j)) where h indexes pairs
 *            (i>j>=1) ordered by i then j, s(k)=floor((k+1)^2/4); computed by
 *            direct search
 * Range:     u8 n <= 58, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t h = 0;
    for (uint64_t i = 2;; i++) {
        unsigned __int128 si = ((unsigned __int128)(i + 1) * (i + 1)) / 4;
        for (uint64_t j = 1; j < i; j++) {
            unsigned __int128 sj = ((unsigned __int128)(j + 1) * (j + 1)) / 4;
            h++;
            if ((si - sj) % (unsigned __int128)n == 0)
                return (seq_t)h;
        }
    }
}
