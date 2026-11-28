/*
 * A173513  a(n) = ceiling(A173510(n)/2).
 * https://oeis.org/A173513
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A173510(n) - floor(A173510(n)/2), where A173510(n) =
 *            A173510(n-1) + A173510(n-2) - floor(A173510(n-1)/2),
 *            A173510(0)=2, A173510(1)=1
 * Range:     u8 n <= 19, u16 n <= 42, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

static seq_t A173510_a(idx_t n)
{
    seq_t p2 = (seq_t)2; /* b(0) */
    seq_t p1 = (seq_t)1; /* b(1) */
    if (n == 0) return p2;
    if (n == 1) return p1;
    for (idx_t i = 2; i <= n; ++i)
    {
        seq_t next = p1 + p2 - p1 / (seq_t)2;
        p2 = p1;
        p1 = next;
    }
    return p1;
}

seq_t a(idx_t n)
{
    seq_t b = A173510_a(n);
    return b - b / (seq_t)2;
}
