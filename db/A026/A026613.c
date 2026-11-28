/*
 * A026613  Number of 2's between n-th 3 and (n+1)st 3 in A026600.
 * https://oeis.org/A026613
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of 2's between the n-th and (n+1)-st 3 in A026600,
 *            where A026600(k) = (sum of base-3 digits of k-1) mod 3 + 1;
 *            computed by a direct scan of the word
 * Range:     u8 n <= 19682, u16 n <= 19682, u32 n <= 19682, u64 n <= 19682,
 *            u128 n <= 19682, big any n
 * Validated: full, pass, 19682 terms through n = 19682 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A026613_letter(idx_t m)
{
    unsigned s = 0;
    while (m != 0) {
        s += (unsigned)(m % 3);
        m /= 3;
    }
    return (s % 3) + 1;
}

seq_t a(idx_t n)
{
    idx_t threes = 0;
    idx_t cnt = 0;
    idx_t m;
    for (m = 0;; m++) {
        unsigned c = A026613_letter(m);
        if (c == 3) {
            threes++;
            if (threes == n + 1) break;
            if (threes == n) cnt = 0;
        } else if (c == 2 && threes >= n) {
            cnt++;
        }
    }
    return (seq_t)cnt;
}
