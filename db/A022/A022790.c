/*
 * A022790  Place where n-th 1 occurs in A023128.
 * https://oeis.org/A022790
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + Sum_{k=0..n-1} floor(k/sqrt(6)); the n-th 1 of
 *            A023128 is at pair (1,n)
 * Range:     u8 n <= 34, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t s = (seq_t)n;
    unsigned __int128 m = 0;
    for (idx_t k = 0; k < n; k++) {
        unsigned __int128 kk = (unsigned __int128)k * (unsigned __int128)k;
        while (6 * (m + 1) * (m + 1) <= kk) m++;
        s += (seq_t)m;
    }
    return s;
}
