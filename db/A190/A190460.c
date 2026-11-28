/*
 * A190460  Positions of 2 in A190457.
 * https://oeis.org/A190460
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190457(m) = 2, where A190457(m) =
 *            floor((4m+3)*phi) - 4*floor(m*phi) - 4, phi=(1+sqrt(5))/2; found
 *            by linear scan
 * Range:     u8 none, u16 n <= 6, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190460_fphi(seq_t k)
{
    seq_t x = (seq_t)5 * k * k;
    seq_t lo = 0, hi = k * 9 / 4 + 2;
    while (lo < hi)
    {
        seq_t mid = (lo + hi + 1) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return (k + lo) / 2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        seq_t mm = (seq_t)m;
        seq_t fm = A190460_fphi((seq_t)4 * mm + 3);
        seq_t fn = A190460_fphi(mm);
        seq_t v = fm - (seq_t)4 * fn - (seq_t)4;
        if (v == 2)
            count++;
    }
    return (seq_t)m;
}
