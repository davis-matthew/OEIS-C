/*
 * A023858  a(n) = 1*t(n) + 2*t(n-1) + ... + k*t(n+1-k), where k =
 *          floor((n+1)/2), t = A023531.
 * https://oeis.org/A023858
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor((n+1)/2)} k*t(n+1-k), t(m) = 1 if m =
 *            j(j+3)/2 (j>=0) else 0 (A023531)
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t K = (n + 1) / 2;
    idx_t lo = n + 1 - K;
    seq_t sum = 0;
    for (idx_t j = 0;; j++) {
        /* m = j(j+3)/2 = j(j+1)/2 + j; safe for j up to ~2^32 */
        idx_t m = j * (j + 3) / 2;
        if (m > n) break;
        if (m >= lo) {
            sum += (seq_t)(n + 1 - m);
        }
    }
    return sum;
}
