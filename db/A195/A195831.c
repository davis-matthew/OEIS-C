/*
 * A195831  Triangle read by rows with T(n,k) = n - A195160(k), n>=1, k>=1, if
 *          (n - A195160(k))>=0.
 * https://oeis.org/A195831
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = r - A195160(k), reading rows r>=1 of the triangle T(r,k)
 *            = r - A195160(k), k>=1, A195160(k) <= r; A195160(2m-1) =
 *            m*(9m-7)/2, A195160(2m) = m*(9m+7)/2
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A195160_b(idx_t k)
{
    idx_t m = (k + 1) / 2;
    if (k & 1)
        return m * (9 * m - 7) / 2;
    return m * (9 * m + 7) / 2;
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t rem = n;
    for (;;) {
        idx_t len = 0;
        while (A195160_b(len + 1) <= r)
            ++len;
        if (rem <= len) {
            return (seq_t)(r - A195160_b(rem));
        }
        rem -= len;
        ++r;
    }
}
