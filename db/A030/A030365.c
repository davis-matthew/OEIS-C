/*
 * A030365  Position of n-th 1 in A030363.
 * https://oeis.org/A030365
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in A030363, the
 *            concatenation of base-3 expansions of Fibonacci(k), k >= 2
 *            (computed by scanning)
 * Range:     u8 n <= 17, u16 n <= 50, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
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
    idx_t ones = 0;
    uint8_t buf[4096];

    while (1) {
        seq_t v = curr;
        size_t len = 0;
        while (v > 0 && len < 4096) {
            buf[len++] = (uint8_t)(v % 3);
            v /= 3;
        }
        if (len == 0) {
            buf[0] = 0;
            len = 1;
        }
        for (size_t i = len; i > 0; i--) {
            consumed++;
            if (buf[i - 1] == 1) {
                ones++;
                if (ones == n) {
                    return (seq_t)consumed;
                }
            }
        }
        seq_t next = prev + curr;
        prev = curr;
        curr = next;
    }
}
