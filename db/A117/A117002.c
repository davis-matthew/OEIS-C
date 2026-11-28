/*
 * A117002  a(n) = sigma(n) + 3*A079667(n).
 * https://oeis.org/A117002
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sigma(n) + 3*A079667(n), where A079667(n) = Sum_{d|n, d <
 *            n/d} (n/d - d); computed by one divisor loop to sqrt(n)
 * Range:     u8 n <= 35, u16 n <= 5039, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sig = 0;
    seq_t diff = 0;
    for (idx_t d = 1; d <= n / d; ++d) {
        if (n % d == 0) {
            idx_t e = n / d;
            sig += (seq_t)d;
            if (e != d) {
                sig += (seq_t)e;
                diff += (seq_t)e - (seq_t)d;
            }
        }
    }
    return sig + (seq_t)3 * diff;
}
