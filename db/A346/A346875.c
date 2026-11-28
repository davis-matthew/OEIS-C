/*
 * A346875  Irregular triangle read by rows in which row n lists the row
 *          A000384(n) of A237591, n >= 1.
 * https://oeis.org/A346875
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = T(R,k) of A237591 with R = A000384(r) = r*(2r-1), where r
 *            = ceil(sqrt(n)) and k = n-(r-1)^2 (row r has 2r-1 terms); T(R,k)
 *            = ceil((R+1)/k-(k+1)/2) - ceil((R+1)/(k+1)-(k+2)/2)
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static int64_t A346875_cdiv(int64_t num, int64_t den)
{
    if (num >= 0)
        return (num + den - 1) / den;
    return num / den;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    uint64_t r = (uint64_t)sqrt((double)n);
    while (r * r < n) ++r;
    while (r > 1 && (r - 1) * (r - 1) >= n) --r;
    uint64_t k = n - (r - 1) * (r - 1);
    int64_t R = (int64_t)(r * (2 * r - 1));
    int64_t K = (int64_t)k;
    int64_t numA = 2 * (R + 1) - K * (K + 1);
    int64_t A = A346875_cdiv(numA, 2 * K);
    int64_t numB = 2 * (R + 1) - (K + 1) * (K + 2);
    int64_t B = A346875_cdiv(numB, 2 * (K + 1));
    return (seq_t)(uint64_t)(A - B);
}
