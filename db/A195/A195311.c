/*
 * A195311  Row sums of A195310.
 * https://oeis.org/A195311
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=0; a(n)-a(n-1) = m for the n-1 steps grouped into runs,
 *            where run m (m=1,2,3,...) has length A026741(m+1) (m+1 if m+1
 *            odd, else (m+1)/2)
 * Range:     u8 n <= 42, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sum = 0;
    idx_t remaining = n - 1;
    idx_t m = 1;
    while (remaining > 0) {
        idx_t q = m + 1;
        idx_t len = (q & 1) ? q : (q >> 1);
        idx_t t = len < remaining ? len : remaining;
        sum += (seq_t)t * (seq_t)m;
        remaining -= t;
        ++m;
    }
    return sum;
}
