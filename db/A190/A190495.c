/*
 * A190495  Positions of 3 in A190491.
 * https://oeis.org/A190495
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A190491(k)=3, where A190491(k) =
 *            floor((3k+1)*sqrt(2)) - 3*floor(k*sqrt(2)) - 1; found by
 *            scanning k upward
 * Range:     u8 n <= 35, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190495_sqrt(unsigned __int128 x)
{
    uint64_t low = 0;
    uint64_t high = (uint64_t)-1;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq == x)
            return mid;
        if (sq < x) {
            low = mid + 1;
        } else {
            if (mid == 0)
                break;
            high = mid - 1;
        }
    }
    return high;
}

static uint64_t A190491_val(uint64_t n)
{
    unsigned __int128 k = (unsigned __int128)3 * n + 1;
    uint64_t m1 = A190495_sqrt((unsigned __int128)2 * k * k);
    uint64_t m2 = A190495_sqrt((unsigned __int128)2 * n * n);
    return m1 - 3 * m2 - 1;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < (uint64_t)n) {
        k++;
        if (A190491_val(k) == 3)
            count++;
    }
    return (seq_t)k;
}
