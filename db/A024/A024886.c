/*
 * A024886  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = A023531, t = (odd natural numbers).
 * https://oeis.org/A024886
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor(n/2)} s(i)*(2(n-i+1)-1), s(i)=1 iff
 *            i=m(m+3)/2 (A023531), t(j)=2j-1
 * Range:     u8 n <= 38, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t k = n / 2;
    seq_t cnt = 0;
    seq_t sumi = 0;
    for (idx_t m = 1;; m++) {
        unsigned __int128 i = ((unsigned __int128)m * (m + 3)) / 2;
        if (i > (unsigned __int128)k)
            break;
        cnt += 1;
        sumi += (seq_t)(idx_t)i;
    }
    return cnt * ((seq_t)n * 2 + 1) - sumi * 2;
}
