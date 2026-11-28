/*
 * A031279  Length of n-th run of digit 3 in A031269.
 * https://oeis.org/A031279
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 3 in the
 *            concatenation of base-5 Fibonacci numbers F2, F3, ... (A031269);
 *            computed by direct scan
 * Range:     u8 n <= 5, u16 n <= 13, u32 n <= 51, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static unsigned char A031279_buf[16384];

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t f_prev = 1, f_cur = 1;
    idx_t run = 0, count = 0;
    while (true) {
        seq_t tmp = f_cur;
        int len = 0;
        while (tmp != 0 && len < 16384) {
            A031279_buf[len++] = (unsigned char)(int)(tmp % 5);
            tmp /= 5;
        }
        for (int i = len - 1; i >= 0; i--) {
            if (A031279_buf[i] == 3) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
        seq_t f_next = f_prev + f_cur;
        f_prev = f_cur;
        f_cur = f_next;
    }
}
