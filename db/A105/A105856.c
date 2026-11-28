/*
 * A105856  a(n) = a(n-1) + A104647(n), a(0) = 0.
 * https://oeis.org/A105856
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(n-1) + A104647(n), a(0) = 0; A104647(n) = A104647(n-1)
 *            mod n + A104647(n-2) mod n, A104647(0)=0, A104647(1)=1
 * Range:     u8 n <= 21, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t p2 = (seq_t)0;  /* A104647(0) */
    seq_t p1 = (seq_t)1;  /* A104647(1) */
    seq_t sum = (seq_t)1;
    for (idx_t i = 2; i <= n; i++)
    {
        seq_t cur = (p1 % (seq_t)i) + (p2 % (seq_t)i);
        p2 = p1;
        p1 = cur;
        sum += cur;
    }
    return sum;
}
