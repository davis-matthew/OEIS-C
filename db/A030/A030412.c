/*
 * A030412  a(n) = (# 1's)-(# 2's) in first n terms of A030401.
 * https://oeis.org/A030412
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 1's) - (# of 2's) among the first n base-4 digits
 *            of the concatenated representations of 1,3,5,7,... (A030401);
 *            computed by direct digit scan
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long c = 0;
    idx_t remaining = n;
    unsigned __int128 m = 1;
    while (remaining > 0) {
        unsigned digs[70];
        int len = 0;
        unsigned __int128 t = m;
        while (t > 0) {
            digs[len++] = (unsigned)(t & 3);
            t >>= 2;
        }
        /* digs[len-1] is the most significant digit */
        int i;
        for (i = len - 1; i >= 0 && remaining > 0; --i) {
            if (digs[i] == 1) c++;
            else if (digs[i] == 2) c--;
            remaining--;
        }
        m += 2;
    }
    return (seq_t)c;
}
