/*
 * A031077  Position of n-th 0 in A031076.
 * https://oeis.org/A031077
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: walk through the base-9 digits of 1, 2, 3, ...
 *            (A031076), reading each number from its most significant digit,
 *            and return the position of the n-th zero digit
 * Range:     u8 n <= 21, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t pos = 0;      /* digits written before the current number */
    uint64_t cnt = 0;      /* zeros seen so far */
    unsigned char d[64];
    for (uint64_t m = 1;; ++m) {
        int L = 0;
        uint64_t t = m;
        while (t > 0) { d[L++] = (unsigned char)(t % 9); t /= 9; }
        /* d[L-1] is the most significant digit, at position pos + 1 */
        for (int k = 0; k < L; ++k) {
            if (d[L - 1 - k] == 0) {
                ++cnt;
                if (cnt == (uint64_t)n) return (seq_t)(pos + (uint64_t)k + 1);
            }
        }
        pos += (uint64_t)L;
    }
}
