/*
 * A030562  (# 1's)-(# 0's) in first n terms of A030548.
 * https://oeis.org/A030562
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (number of 1's) - (number of 0's) among the first n
 *            digits of A030548 (base-6 digits of 1,2,3,... concatenated);
 *            computed by direct digit scan
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long ones = 0, zeros = 0;
    idx_t remaining = n;
    idx_t k = 1;
    while (remaining > 0) {
        unsigned char buf[40];
        int len = 0;
        idx_t t = k;
        while (t > 0) {
            buf[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        /* buf holds digits least significant first; take from the most significant end */
        for (int i = len - 1; i >= 0 && remaining > 0; --i, --remaining) {
            if (buf[i] == 1) ones++;
            else if (buf[i] == 0) zeros++;
        }
        k++;
    }
    return (seq_t)(ones - zeros);
}
