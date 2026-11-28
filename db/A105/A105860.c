/*
 * A105860  Numbers m such that A104647(m) < A104647(m-1) + A104647(m-2).
 * https://oeis.org/A105860
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 2 with b(m) < b(m-1) + b(m-2), where b =
 *            A104647: b(k) = b(k-1) mod k + b(k-2) mod k, b(0) = 0, b(1) = 1
 *            (direct scan)
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t p2 = (seq_t)0;  /* b(m-2) */
    seq_t p1 = (seq_t)1;  /* b(m-1) */
    idx_t count = 0;
    idx_t m = 1;
    for (;;)
    {
        m++;
        seq_t mm = (seq_t)m;
        seq_t cur = (p1 % mm) + (p2 % mm);
        if (cur < p1 + p2)
        {
            count++;
            if (count == n) return (seq_t)m;
        }
        p2 = p1;
        p1 = cur;
    }
}
