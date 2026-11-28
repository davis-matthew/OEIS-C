/*
 * A188971  Positions of 0 in A188970; complement of A188972.
 * https://oeis.org/A188971
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A188970, where A188970(1)=0,
 *            A188970(k)=A188970((k+3)/4) if k==1 (mod 4), else
 *            1-A188970(k-floor((k+3)/4)); computed by a linear scan
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A188970_val(idx_t m)
{
    int flips = 0;
    while (m > 1) {
        if ((m & 3) == 1) {
            m = (m + 3) >> 2;
        } else {
            m -= (m + 3) >> 2;
            flips ^= 1;
        }
    }
    return flips;
}

seq_t a(idx_t n)
{
    static idx_t last_n = 0;
    static idx_t last_pos = 0;
    if (n < 1)
        return 0;
    if (n < last_n) {
        last_n = 0;
        last_pos = 0;
    }
    idx_t cnt = last_n;
    idx_t pos = last_pos;
    while (cnt < n) {
        pos++;
        if (A188970_val(pos) == 0)
            cnt++;
    }
    last_n = cnt;
    last_pos = pos;
    return (seq_t)pos;
}
