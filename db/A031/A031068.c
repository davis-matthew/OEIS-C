/*
 * A031068  Position of n-th 0 in A031067.
 * https://oeis.org/A031068
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A031067, the digit string
 *            formed by concatenating the base-8 representations of F(2),
 *            F(3), F(4), ... (F(1)=F(2)=1). Computed by scanning the digits
 *            of successive Fibonacci numbers and counting zeros
 * Range:     u8 n <= 3, u16 n <= 8, u32 n <= 32, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    static char buf[200000];
    if (n == 0) return (seq_t)0;

    seq_t prev = 0, cur = 1;
    idx_t pos = 0;
    idx_t zeros = 0;

    for (;;) {
        seq_t next = prev + cur;
        prev = cur;
        cur = next;

        /* Base-8 digits, least significant first. */
        seq_t t = next;
        idx_t len = 0;
        while (t != 0) {
            buf[len++] = (char)(int)(t % 8);
            t = t / 8;
        }
        if (len == 0) { buf[0] = 0; len = 1; }

        /* Scan most significant first. */
        for (idx_t i = len; i > 0; --i) {
            pos++;
            if (buf[i - 1] == 0) {
                zeros++;
                if (zeros == n) return (seq_t)pos;
            }
        }
    }
}
