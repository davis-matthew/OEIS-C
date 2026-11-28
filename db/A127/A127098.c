/*
 * A127098  Triangle T(n,m) read by rows: product A127093 * A127094.
 * https://oeis.org/A127098
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,m) = Sum_{k=m..n, k|n} k * j * [j | k], j = k+1-m (A127093 *
 *            A127094 product); a(n) is the flattened triangle read by rows
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t r = 1;
    idx_t start = 1; /* index of first element of row r */
    while (start + r <= n) {
        start += r;
        r++;
    }
    idx_t m = n - start + 1;
    seq_t sum = 0;
    for (idx_t k = m; k <= r; k++) {
        if (r % k != 0) continue;
        idx_t j = k + 1 - m;
        if (k % j != 0) continue;
        sum += (seq_t)k * (seq_t)j;
    }
    return sum;
}
