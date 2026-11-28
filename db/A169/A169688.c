/*
 * A169688  A169648(4n+4) - A147582(4n+5).
 * https://oeis.org/A169688
 *
 * Offset:    -1    (a(-1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 4*b(n), where b(-1)=0, b(0)=1, and for n>=1, n=2^k+j
 *            (0<=j<2^k): b(n) = 3*b(j) + f, f = 3*(j+1) if j+1 = 2^k, f = j+1
 *            if j+1 is a smaller power of 2, else 0 (b is A169689 =
 *            (A169648(4n+4)-A147582(4n+5))/4)
 * Range:     u8 n <= 6, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A169688_b(idx_t n)
{
    if (n < 0) return (seq_t)0;
    if (n == 0) return (seq_t)1;

    int k = 0;
    while (((idx_t)1 << (k + 1)) <= n) ++k;
    idx_t pow2 = (idx_t)1 << k;
    idx_t j = n - pow2;
    idx_t jp1 = j + 1;

    seq_t f = 0;
    if ((jp1 & (jp1 - 1)) == 0) {
        if (jp1 == pow2) f = (seq_t)3 * (seq_t)jp1;
        else f = (seq_t)jp1;
    }
    return (seq_t)3 * A169688_b(j) + f;
}

seq_t a(idx_t n)
{
    return (seq_t)4 * A169688_b(n);
}
