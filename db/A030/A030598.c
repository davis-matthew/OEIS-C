/*
 * A030598  Length of n-th run of digit 3 in A030588.
 * https://oeis.org/A030598
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 3 in the base-6
 *            digit string of the odd numbers 1,3,5,... (A030588); computed by
 *            scanning that string
 * Range:     u8 n <= 20000, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t odd;
    uint64_t count = 0;
    uint64_t cur = 0;
    for (odd = 1;; odd += 2) {
        int digits[48];
        int len = 0;
        uint64_t t = odd;
        int i;
        while (t > 0) {
            digits[len++] = (int)(t % 6);
            t /= 6;
        }
        for (i = len - 1; i >= 0; --i) {
            if (digits[i] == 3) {
                ++cur;
            } else if (cur > 0) {
                ++count;
                if (count == (uint64_t)n) return (seq_t)cur;
                cur = 0;
            }
        }
    }
}
