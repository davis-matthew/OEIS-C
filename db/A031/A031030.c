/*
 * A031030  Position of n-th 2 in A031027.
 * https://oeis.org/A031030
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in A031027, the
 *            concatenation of F(2), F(3), ... written in base 7 (computed by
 *            scanning the digits)
 * Range:     u8 n <= 3, u16 n <= 12, u32 n <= 44, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    seq_t f_prev = 1;  /* F1 */
    seq_t f_curr = 1;  /* F2 */
    idx_t pos = 0;
    idx_t count = 0;

    while (1) {
        seq_t tmp = f_curr;
        size_t len = 0;
        while (tmp > 0) {
            tmp = tmp / 7;
            len++;
        }

        unsigned char *digits = (unsigned char *)malloc(len ? len : 1);
        seq_t cur = f_curr;
        for (size_t i = 0; i < len; ++i) {
            digits[len - 1 - i] = (unsigned char)(int)(cur % 7);
            cur = cur / 7;
        }

        for (size_t i = 0; i < len; ++i) {
            pos++;
            if (digits[i] == 2) {
                count++;
                if (count == n) {
                    free(digits);
                    return (seq_t)pos;
                }
            }
        }
        free(digits);

        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
}
