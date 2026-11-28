/*
 * A261333  a(n) = 10*(A256100(n+1)-1) + A007376(n+1), a simple variation of
 *          A065649.
 * https://oeis.org/A261333
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = 10*(A256100(n+1)-1) + A007376(n+1); computed by scanning
 *            the digits of 1,2,3,... (concatenated) up to position n+1
 * Range:     u8 n <= 203, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    idx_t m = n + 1;            /* 1-based position in 1,2,3,... digit string */
    idx_t counts[10] = {0,0,0,0,0,0,0,0,0,0};
    idx_t pos = 0;

    for (idx_t num = 1; ; ++num) {
        int digs[24];
        int len = 0;
        idx_t t = num;
        while (t > 0) {
            digs[len++] = (int)(t % 10);
            t /= 10;
        }
        for (int j = len - 1; j >= 0; --j) {
            int d = digs[j];
            counts[d]++;
            pos++;
            if (pos == m) {
                return (seq_t)10 * (seq_t)(counts[d] - 1) + (seq_t)d;
            }
        }
    }
}
