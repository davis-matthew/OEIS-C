/*
 * A030371  a(n)=(# 1's)-(# 0's) in first n terms of A030363.
 * https://oeis.org/A030371
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# 1's) - (# 0's) in the first n digits of A030363, the
 *            base-3 expansions of F(2), F(3), F(4), ... concatenated
 * Range:     u8 n <= 40, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    seq_t prev = 1;   /* F1 */
    seq_t curr = 1;   /* F2 */
    idx_t consumed = 0;
    idx_t ones = 0, zeros = 0;
    uint8_t buf[4096];

    while (consumed < n) {
        seq_t v = curr;
        size_t len = 0;
        while (v > 0) {
            buf[len++] = (uint8_t)(long long)(v % 3);
            v /= 3;
        }
        /* digits most significant first */
        for (size_t i = len; i > 0 && consumed < n; i--) {
            uint8_t d = buf[i - 1];
            if (d == 1) ones++;
            else if (d == 0) zeros++;
            consumed++;
        }
        seq_t next = prev + curr;
        prev = curr;
        curr = next;
    }
    return (seq_t)(ones - zeros);
}
