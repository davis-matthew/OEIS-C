/*
 * A190226  Positions of 1 in A190224; complement of A190225.
 * https://oeis.org/A190226
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A190224(k)=1, i.e. k odd and floor(k*sqrt(3))
 *            odd; found by scanning odd k
 * Range:     u8 n <= 3, u16 n <= 39, u32 n <= 2750, u64 n <= 2750,
 *            u128 n <= 2750, big any n
 * Validated: full, pass, 2750 terms through n = 2750 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A190226_floor_sqrt(seq_t v)
{
    if (v == 0) return 0;
    seq_t high = 1;
    while (high <= v / high) {
        high += high;
    }
    seq_t low = high / 2;
    while (low + 1 < high) {
        seq_t mid = (low + high) / 2;
        if (mid <= v / mid) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return low;
}

static seq_t A190226_a224(idx_t n)
{
    if ((n & 1ULL) == 0) return 0;
    seq_t tmp = (seq_t)n;
    tmp *= tmp;
    tmp *= (seq_t)3;
    seq_t t = A190226_floor_sqrt(tmp);
    return t & 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 1;
    for (;; m += 2) {
        if (A190226_a224(m) == 1) {
            count++;
            if (count == n) break;
        }
    }
    return (seq_t)m;
}
