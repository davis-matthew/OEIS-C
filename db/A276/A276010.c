/*
 * A276010  a(0) = 0, for n >= 1, a(n) = A275736(n) OR a(A257684(n)), where OR
 *          is given by A003986.
 * https://oeis.org/A276010
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(0) = 0; a(n) = A275736(n) OR a(A257684(n)) for n >= 1.
 *            Computed by iterating n -> A257684(n), which strictly decreases,
 *            and OR-ing together A275736 of each value
 * Range:     u8 n <= 40320, u16 n <= 40320, u32 n <= 40320, u64 n <= 40320,
 *            u128 n <= 40320, big any n
 * Validated: full, pass, 40321 terms through n = 40320 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t res = 0;
    while (n > 0) {
        idx_t m = n;
        idx_t next = 0;
        idx_t w = 1;
        unsigned bit = 0;
        for (idx_t k = 1; m > 0; k++, bit++) {
            idx_t d = m % (k + 1);   /* factorial-base digit at position k */
            m /= (k + 1);
            if (d == 1) res |= ((seq_t)1 << bit);   /* A275736 part */
            if (k >= 2) {                            /* A257684 part */
                idx_t nd = d > 0 ? d - 1 : 0;
                next += nd * w;
                w *= k;
            }
        }
        n = next;
    }
    return res;
}
