/*
 * A105032  Binary equivalents of A103745.
 * https://oeis.org/A105032
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007088(A103745(n)), where A103745(n) = Sum_{k>=1, k == n
 *            (mod 2^k)} 2^(k-1); so a(n) = Sum_{k>=1, k == n (mod 2^k)}
 *            10^(k-1)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 10, u64 n <= 20, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sum = 0;
    seq_t p = 1; /* 10^(k-1) */

    if (n == 0)
        return 0;

    for (idx_t k = 1; k <= n; ++k)
    {
        int ok = 0;
        if (k == n)
            ok = 1; /* the term k = n always satisfies the condition */
        else if (k < 63 && (((uint64_t)1 << k) <= n) &&
                 (n % ((idx_t)1 << k)) == k)
            ok = 1;
        if (ok)
            sum += p;
        if (k < n)
            p *= 10;
    }

    return sum;
}
