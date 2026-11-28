/*
 * A169698  A bisection of A169697.
 * https://oeis.org/A169698
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A169697(2n), where A169697(k) =
 *            (3^(m+1)-2^(m+1))*3^popcount(t), k = 2^m*(2t+1)
 * Range:     u8 n <= 15, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   pow2, pow3
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/pow2.h"
#include "../utils/pow3.h"

static seq_t A169697_a(idx_t n)
{
    if (n == 0)
        return 0;

    idx_t m = 0;
    idx_t tmp = n;
    while ((tmp & 1ULL) == 0) {
        tmp >>= 1;
        ++m;
    }

    idx_t t = (tmp - 1) >> 1;
    idx_t wt = (idx_t)__builtin_popcountll((unsigned long long)t);

    seq_t part1 = pow3(m + 1) - pow2(m + 1);
    seq_t part2 = pow3(wt);

    return part1 * part2;
}

seq_t a(idx_t n)
{
    return A169697_a(2 * n);
}
