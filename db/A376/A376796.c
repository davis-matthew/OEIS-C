/*
 * A376796  Table T(n, k) read by upward antidiagonals. T(n,1) = A376180,
 *          T(n,2) = A376180(A376180(n)), T(n,3) =
 *          A376180(A376180(A376180(n))) and so on.
 * https://oeis.org/A376796
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A376180 applied k times to n, read by upward
 *            antidiagonals (a(idx) -> d with d(d-1)/2 < idx <= d(d+1)/2, j =
 *            idx - d(d-1)/2 - 1, n = d-j, k = j+1)
 * Range:     u8 n <= 9870, u16 n <= 9870, u32 n <= 9870, u64 n <= 9870,
 *            u128 n <= 9870, big any n
 * Validated: full, pass, 9870 terms through n = 9870 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A376180_step(idx_t n)
{
    idx_t r = 1;
    while (((unsigned __int128)r * r * (r + 1)) / 2 < n)
        ++r;

    unsigned __int128 r128 = r;
    unsigned __int128 offset = (r128 - 1) * (r128 - 1) * r128 / 2;
    unsigned __int128 k = n - offset;
    unsigned __int128 m = r128 * (3 * r128 - 1) / 2;
    unsigned __int128 c = (m + 2) / 2;
    unsigned __int128 p;
    int k_odd = (int)(k & 1);
    int m_odd = (int)(m & 1);

    if (k_odd) {
        if (m_odd) p = (m - k + 2) / 2;
        else       p = (k + m + 1) / 2;
    } else {
        if (m_odd) p = c + k / 2;
        else       p = c - k / 2;
    }
    return (idx_t)(offset + p);
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    while (d * (d + 1) / 2 < n)
        ++d;
    idx_t j = n - d * (d - 1) / 2 - 1;
    idx_t row = d - j;
    idx_t k = j + 1;
    idx_t x = row;
    for (idx_t i = 0; i < k; ++i)
        x = A376180_step(x);
    return (seq_t)x;
}
