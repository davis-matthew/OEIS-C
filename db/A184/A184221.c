/*
 * A184221  a(n) = A184220(n)/A133150(n) unless A133150(n) = 0 in which case
 *          a(n) = 0.
 * https://oeis.org/A184221
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m/d where m = (n-1)^2 - 2 = A184220(n) and d is the
 *            smallest divisor of m exceeding 2n+1 (A133150(n)); a(n) = 0 if
 *            no such d (n <= 4). Computed by searching for the largest q | m
 *            with q*(2n+1) < m
 * Range:     u8 n <= 17, u16 n <= 258, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 5) return 0;
    seq_t nn = (seq_t)n;
    seq_t t = nn - 1;
    seq_t m = t * t - 2;
    seq_t w = nn * 2 + 1;
    seq_t q = (m - 1) / w;
    while (q > 1) {
        if (m % q == 0) return q;
        --q;
    }
    return 1;
}
