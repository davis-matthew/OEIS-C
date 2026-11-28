/*
 * A030421  Length of n-th run of digit 2 in A030413.
 * https://oeis.org/A030421
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in the
 *            concatenation of base-4 representations of Fibonacci numbers
 *            F(2), F(3), ... (A030413); computed by scanning the digit stream
 * Range:     u8 n <= 15, u16 n <= 31, u32 n <= 86, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t runs = 0;
    idx_t cur = 0;
    seq_t f_prev = (seq_t)1;
    seq_t f_curr = (seq_t)2;

    while (1) {
        seq_t x = f_prev;
        seq_t p = (seq_t)1;
        while (p <= x / 4) p = p * 4;

        while (p != (seq_t)0) {
            seq_t d = (x / p) % 4;
            if (d == (seq_t)2) {
                cur++;
            } else {
                if (cur > 0) {
                    runs++;
                    if (runs == n) return (seq_t)cur;
                    cur = 0;
                }
            }
            p = p / 4;
        }

        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
}
