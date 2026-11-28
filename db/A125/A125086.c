/*
 * A125086  Even numbers not in A036990.
 * https://oeis.org/A125086
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th even number k such that, reading the binary
 *            expansion of k from right to left, at some point the count of
 *            1's exceeds the count of 0's (i.e. even k not in A036990)
 * Range:     u8 n <= 58, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t candidate = 0;

    for (;;) {
        candidate += 2;
        seq_t m = candidate;
        int diff = 0;          /* zeros minus ones in the processed suffix */
        bool bad = false;

        while (m > 0) {
            if ((m & 1) == 0)
                diff++;
            else
                diff--;
            if (diff < 0) {
                bad = true;
                break;
            }
            m >>= 1;
        }

        if (bad) {
            count++;
            if (count == n)
                return candidate;
        }
    }
}
