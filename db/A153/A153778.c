/*
 * A153778  Binary sequence constructed like a Stern-Brocot tree between 0 and
 *          1, where XOR is applied instead of the mediant operation.
 * https://oeis.org/A153778
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(1) = 1; for n>1 with p = A025480(n-1), q = A025480(n): a(n) =
 *            a(p) XOR a(q) if p,q both nonzero; = 1 - a(p) if q = 0; = a(q)
 *            if p = 0
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A153778_A025480(idx_t n)
{
    while (n & 1ULL)
        n >>= 1;
    return n >> 1;
}

static int A153778_rec(idx_t n)
{
    idx_t p, q;
    if (n <= 1)
        return 1;
    p = A153778_A025480(n - 1);
    q = A153778_A025480(n);
    if (p != 0 && q != 0)
        return A153778_rec(p) ^ A153778_rec(q);
    if (q == 0)
        return 1 - A153778_rec(p);
    return A153778_rec(q);
}

seq_t a(idx_t n)
{
    return (seq_t)A153778_rec(n);
}
