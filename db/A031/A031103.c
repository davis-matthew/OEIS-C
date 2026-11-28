/*
 * A031103  Position of n-th 2 in A031100.
 * https://oeis.org/A031103
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in A031100 (digits of
 *            1,3,5,7,... written in base 9 and concatenated); computed by
 *            scanning the digit stream
 * Range:     u8 n <= 43, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned char A031103_digit_at(idx_t m, int *len, unsigned char *d)
{
    int i = 0;
    do {
        d[i++] = (unsigned char)(m % 9);
        m /= 9;
    } while (m != 0);
    *len = i;
    return 0;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t pos = 0;
    for (idx_t m = 1; ; m += 2) {
        unsigned char d[40];
        int len;
        A031103_digit_at(m, &len, d);
        for (int k = len; k > 0; --k) {
            ++pos;
            if (d[k - 1] == 2) {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
        }
    }
}
