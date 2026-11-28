/*
 * A105857  Where records occur in A104647.
 * https://oeis.org/A105857
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th strict record in A104647, where
 *            A104647(k) = A104647(k-1) mod k + A104647(k-2) mod k,
 *            A104647(0)=0, A104647(1)=1; a(0)=0, a(1)=1. Computed by scanning
 *            A104647
 * Range:     u8 n <= 20, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    seq_t p2 = (seq_t)0;   /* A104647(i-2) */
    seq_t p1 = (seq_t)1;   /* A104647(i-1) */
    seq_t best = (seq_t)1; /* current record value */
    idx_t count = 1;       /* records found so far, beyond index 0 (index 1 is record #1) */
    idx_t i = 1;
    while (count < n)
    {
        i++;
        seq_t cur = (p1 % (seq_t)i) + (p2 % (seq_t)i);
        p2 = p1;
        p1 = cur;
        if (cur > best)
        {
            best = cur;
            count++;
        }
    }
    return (seq_t)i;
}
