/*
 * A026612  a(n) = number of 1's between n-th 3 and (n+1)st 3 in A026600.
 * https://oeis.org/A026612
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of 1's between the n-th and (n+1)st 3 in A026600,
 *            where A026600(k) = (digit sum of k-1 in base 3) mod 3 + 1
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A026600_letter(idx_t k)
{
    /* k >= 1 */
    idx_t m = k - 1;
    unsigned s = 0;
    while (m != 0) {
        s += (unsigned)(m % 3);
        m /= 3;
    }
    return (s % 3) + 1;
}

seq_t a(idx_t n)
{
    idx_t pos = 1;
    idx_t threes = 0;
    /* find the n-th 3 */
    for (;; pos++) {
        if (A026600_letter(pos) == 3) {
            threes++;
            if (threes == n) break;
        }
    }
    /* count 1's up to the next 3 */
    seq_t ones = 0;
    for (pos++;; pos++) {
        unsigned c = A026600_letter(pos);
        if (c == 3) break;
        if (c == 1) ones++;
    }
    return ones;
}
