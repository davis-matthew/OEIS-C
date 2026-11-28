/*
 * A205849  s(k)-s(j), where the pairs (k,j) are given by A205847 and A205848,
 *          and s(k) denotes the (k+1)-st Fibonacci number.
 * https://oeis.org/A205849
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = F(k+1) - F(j+1), where (k,j) is the n-th pair (k
 *            ascending, then j ascending) with j<k and F(k+1) == F(j+1) (mod
 *            4); found by enumeration
 * Range:     u8 n <= 18, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A205849_res(uint64_t i)
{
    static const unsigned t[6] = {1, 1, 2, 3, 1, 0};
    return t[i % 6];
}

static seq_t A205849_fib(uint64_t m)
{
    seq_t x = 0, y = 1;
    for (uint64_t i = 0; i < m; ++i) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t rem = (uint64_t)n;
    if (rem == 0) return (seq_t)0;
    uint64_t count[4] = {0, 0, 0, 0};
    for (uint64_t k = 1;; ++k) {
        unsigned rk = A205849_res(k);
        uint64_t cnt = count[rk];
        if (rem <= cnt) {
            uint64_t seen = 0;
            for (uint64_t j = 1; j < k; ++j) {
                if (A205849_res(j) == rk) {
                    ++seen;
                    if (seen == rem)
                        return A205849_fib(k + 1) - A205849_fib(j + 1);
                }
            }
        }
        rem -= cnt;
        count[rk]++;
    }
}
