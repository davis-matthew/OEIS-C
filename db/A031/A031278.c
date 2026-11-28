/*
 * A031278  Length of n-th run of digit 2 in A031269.
 * https://oeis.org/A031278
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in the digit
 *            string A031269, which is the base-5 expansions of F(2), F(3),
 *            F(4), ... concatenated (F(1)=F(2)=1, F(k)=F(k-1)+F(k-2));
 *            computed by scanning that string
 * Range:     u8 n <= 4, u16 n <= 15, u32 n <= 50, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t prev = 1;   /* F1 */
    seq_t cur = 1;    /* F2 */
    idx_t count = 0;
    idx_t run = 0;
    while (true) {
        /* highest power of 5 not exceeding cur */
        seq_t p = 1;
        while (p <= cur / 5) p *= 5;
        seq_t rem = cur;
        while (true) {
            seq_t d = rem / p;
            rem = rem % p;
            if (d == 2) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
            if (p == 1) break;
            p /= 5;
        }
        seq_t nxt = prev + cur;
        prev = cur;
        cur = nxt;
    }
}
