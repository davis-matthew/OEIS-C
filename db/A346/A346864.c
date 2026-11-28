/*
 * A346864  Irregular triangle read by rows in which row n lists the row
 *          A014105(n) of A237591, n >= 1.
 * https://oeis.org/A346864
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = T(r,k) of A237591 with r = A014105(j) = j*(2*j+1), where
 *            the n-th flattened term lies in row j (row j has 2j entries) at
 *            column k; T(r,k) = ceil((r+1)/k - (k+1)/2) - ceil((r+1)/(k+1) -
 *            (k+2)/2)
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static int64_t A346864_ceil_div(int64_t num, int64_t den)
{
    if (num >= 0)
        return (num + den - 1) / den;
    return num / den;
}

static uint64_t A346864_isqrt(uint64_t x)
{
    uint64_t s = (uint64_t)sqrt((double)x);
    while (s * s > x) --s;
    while ((s + 1) * (s + 1) <= x) ++s;
    return s;
}

seq_t a(idx_t m)
{
    uint64_t mm = (uint64_t)m;
    uint64_t j = (1 + A346864_isqrt(4 * (mm - 1) + 1)) / 2;   /* row */
    uint64_t k = mm - j * (j - 1);                            /* column, 1-based */
    int64_t r = (int64_t)(j * (2 * j + 1));
    int64_t K = (int64_t)k;

    int64_t numA = 2 * (r + 1) - K * (K + 1);
    int64_t A = A346864_ceil_div(numA, 2 * K);
    int64_t numB = 2 * (r + 1) - (K + 1) * (K + 2);
    int64_t B = A346864_ceil_div(numB, 2 * (K + 1));

    return (seq_t)(uint64_t)(A - B);
}
