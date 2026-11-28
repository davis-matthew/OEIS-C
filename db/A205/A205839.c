/*
 * A205839  s(k)-s(j), where the pairs (k,j) are given by A205837 and A205838.
 * https://oeis.org/A205839
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(k)-s(j) with s(m)=Fibonacci(m+1); (k,j) is the n-th
 *            pair with j<k and s(k)-s(j) even, ordered by k then j (A205837,
 *            A205838)
 * Range:     u8 n <= 34, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static idx_t A205839_cnt(idx_t k)
{
    if (k <= 2) return 0;
    idx_t m = k - 1;
    idx_t c2 = (m >= 2) ? ((m - 2) / 3 + 1) : 0;
    if (k % 3 == 2) return c2;
    return m - c2;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t sum = 0, k = 3, j = 0;
    for (;; ++k) {
        idx_t c = A205839_cnt(k);
        if (sum + c >= n) {
            idx_t i = n - sum;
            if (k % 3 == 2) j = 2 + (i - 1) * 3;
            else j = (3 * i) / 2;
            break;
        }
        sum += c;
    }
    /* iterate Fibonacci up to F(k+1), capturing F(j+1) */
    seq_t f0 = 0, f1 = 1, fj = 0;
    for (idx_t i = 0; i <= k + 1; ++i) {
        if (i == j + 1) fj = f0;
        if (i == k + 1) return f0 - fj;
        seq_t t = f0 + f1;
        f0 = f1;
        f1 = t;
    }
    return 0;
}
