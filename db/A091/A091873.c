/*
 * A091873  Square roots of A068165.
 * https://oeis.org/A091873
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = sqrt(A068165(n)); search for the least r such that r^2
 *            contains the decimal digits of n as a subsequence
 * Range:     u8 n <= 102, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    char nd[32];
    int nl = 0;
    uint64_t t = (uint64_t)n;
    if (t == 0) { nd[nl++] = 0; }
    while (t > 0) { nd[nl++] = (char)(t % 10); t /= 10; }
    /* nd[0] is the least significant digit of n */

    for (uint64_t r = 1;; ++r) {
        uint64_t s = r * r;
        int j = 0;
        /* greedy match from least significant digits */
        while (s > 0 && j < nl) {
            if ((char)(s % 10) == nd[j]) ++j;
            s /= 10;
        }
        if (j == nl) return (seq_t)r;
    }
}
