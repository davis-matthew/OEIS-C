/*
 * A353384  Irregular triangle T(n,k) with row n listing A003592(j) not
 *          divisible by 20 such that A352218(A003592(j)) = n.
 * https://oeis.org/A353384
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, base, tabf
 * Formula:   row 0: 1; row n >= 1: 2^(2n-1), 2^(2n), 5^n, 2*5^n (in increasing order; products only)
 * Range:     u8 n <= 13, u16 n <= 26, u32 n <= 54, u64 n <= 110,
 *            u128 n <= 219, big any n
 * Validated: full, pass, 5723 terms through n = 5722 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx;
    if (N == 0) return 1;
    uint64_t n = (N - 1) / 4 + 1, pos = (N - 1) % 4;
    seq_t v = 1;
    if (pos < 2) { for (uint64_t i = 0; i < 2 * n - 1 + pos; i++) v *= (seq_t)2; return v; }
    for (uint64_t i = 0; i < n; i++) v *= (seq_t)5;
    return pos == 3 ? (seq_t)2 * v : v;
}
