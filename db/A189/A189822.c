/*
 * A189822  Positions of 1 in A189820; complement of A003278.
 * https://oeis.org/A189822
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k >= 1 such that k-1 has a digit 2 in base 3
 *            (complement of A003278); found by binary search on k - #{j<=k :
 *            j-1 has only digits 0,1 in base 3}
 * Range:     u8 n <= 217, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A189822_cnt(idx_t x)
{
    /* number of m in [0, x-1] whose ternary digits are all 0/1 */
    if (x == 0) return 0;
    idx_t M = x - 1;
    int d[44];
    int len = 0;
    while (M) { d[len++] = (int)(M % 3); M /= 3; }
    idx_t c = 0;
    int i;
    for (i = len - 1; i >= 0; i--) {
        if (d[i] == 0) continue;
        if (d[i] == 1) {
            c += ((idx_t)1 << i);
        } else {
            c += ((idx_t)1 << (i + 1));
            return c;
        }
    }
    return c + 1;
}

seq_t a(idx_t n)
{
    idx_t lo = n, hi = 2 * n + 4;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (mid - A189822_cnt(mid) >= n) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)lo;
}
