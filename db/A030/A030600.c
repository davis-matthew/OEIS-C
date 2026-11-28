/*
 * A030600  Length of the n-th run of digit 5 in A030588.
 * https://oeis.org/A030600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 5 in the
 *            concatenated base-6 expansions of the odd numbers 1, 3, 5, ...
 *            (A030588); computed by scanning the digit stream
 * Range:     u8 n <= 68, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t runs = 0;
    idx_t cur = 0;
    seq_t odd = 1;
    int digs[200];

    while (1) {
        int len = 0;
        seq_t t = odd;
        while (t > 0) {
            digs[len++] = (int)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (digs[i] == 5) {
                ++cur;
            } else if (cur > 0) {
                ++runs;
                if (runs == n) return (seq_t)cur;
                cur = 0;
            }
        }
        odd += 2;
    }
}
