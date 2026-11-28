/*
 * A346873  Triangle read by rows in which row n lists the row A000217(n) of
 *          A237591, n >= 1.
 * https://oeis.org/A346873
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A237591(n(n+1)/2, k), with A237591(r,k) = ceil((r+1)/k
 *            - (k+1)/2) - ceil((r+1)/(k+1) - (k+2)/2); row n has n terms
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int64_t A346873_cdiv(int64_t num, int64_t den)
{
    if (num >= 0)
        return (num + den - 1) / den;
    return num / den;
}

seq_t a(idx_t m)
{
    /* find row n: smallest n with n(n+1)/2 >= m */
    uint64_t lo = 1, hi = 6000000000ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t >= (unsigned __int128)m)
            hi = mid;
        else
            lo = mid + 1;
    }
    uint64_t n = lo;
    uint64_t k = (uint64_t)m - n * (n - 1) / 2;
    int64_t r = (int64_t)(n * (n + 1) / 2);
    int64_t K = (int64_t)k;

    int64_t numA = 2 * (r + 1) - K * (K + 1);
    int64_t A = A346873_cdiv(numA, 2 * K);
    int64_t numB = 2 * (r + 1) - (K + 1) * (K + 2);
    int64_t B = A346873_cdiv(numB, 2 * (K + 1));
    return (seq_t)(uint64_t)(A - B);
}
