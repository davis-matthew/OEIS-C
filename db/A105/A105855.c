/*
 * A105855  A104647(n+1) - A104647(n).
 * https://oeis.org/A105855
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A104647(n+1) - A104647(n), where A104647(n) =
 *            A104647(n-1) mod n + A104647(n-2) mod n, A104647(0) = 0,
 *            A104647(1) = 1
 * Range:     i8 n <= 78, i16 n <= 1000, i32 n <= 1000, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t p2 = (seq_t)0;  /* A104647(0) */
    seq_t p1 = (seq_t)1;  /* A104647(1) */
    if (n == 0) return p1 - p2;
    for (idx_t i = 2; i <= n + 1; i++)
    {
        seq_t cur = (p1 % (seq_t)i) + (p2 % (seq_t)i);
        p2 = p1;
        p1 = cur;
    }
    /* p1 = A104647(n+1), p2 = A104647(n) */
    return p1 - p2;
}
