/*
 * A031032  Position of n-th 4 in A031027.
 * https://oeis.org/A031032
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the concatenation of
 *            base-7 Fibonacci numbers F(2), F(3), ... (A031027); found by
 *            scanning
 * Range:     u8 n <= 3, u16 n <= 10, u32 n <= 47, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned char digits[1024];
    seq_t f_prev = 1; /* F1 */
    seq_t f_curr = 1; /* F2 */
    idx_t cum = 0;    /* digits consumed so far */
    idx_t cnt = 0;    /* number of 4s seen so far */

    while (1) {
        int len = 0;
        seq_t t = f_curr;
        while (t > 0) {
            digits[len++] = (unsigned char)(t % 7);
            t = t / 7;
        }
        /* digits[len-1] is the most significant digit */
        for (int i = len - 1; i >= 0; --i) {
            cum++;
            if (digits[i] == 4) {
                cnt++;
                if (cnt == n) return (seq_t)cum;
            }
        }
        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
}
