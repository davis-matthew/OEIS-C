/*
 * A341218  a(n) is the number of numbers k such that A340873(k) = n.
 * https://oeis.org/A341218
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of k with A340873(k) = n; computed by a depth-n
 *            DFS over the reverse tree of A245471 starting at 1 (a(0)=1).
 *            Predecessors of m: 2m, and, if m is even with x=m/2 of odd
 *            popcount and x>1, the inverse Gray code of x
 * Range:     u8 n <= 17, u16 n <= 35, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A341218_invgray(uint64_t x)
{
    x ^= x >> 1;
    x ^= x >> 2;
    x ^= x >> 4;
    x ^= x >> 8;
    x ^= x >> 16;
    x ^= x >> 32;
    return x;
}

static seq_t A341218_cnt(uint64_t m, idx_t d, idx_t n)
{
    if (d == n) return (seq_t)1;
    seq_t total = 0;
    if (d + 1 == n) {
        total = 1;
        if ((m & 1) == 0) {
            uint64_t x = m >> 1;
            if (x > 1 && (__builtin_popcountll(x) & 1)) total += 1;
        }
        return total;
    }
    total = A341218_cnt(m << 1, d + 1, n);
    if ((m & 1) == 0) {
        uint64_t x = m >> 1;
        if (x > 1 && (__builtin_popcountll(x) & 1)) {
            total += A341218_cnt(A341218_invgray(x), d + 1, n);
        }
    }
    return total;
}

seq_t a(idx_t n)
{
    return A341218_cnt(1, 0, n);
}
