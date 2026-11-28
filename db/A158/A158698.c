/*
 * A158698  Numbers not occurring in A073627.
 * https://oeis.org/A158698
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not in A073627, where A073627 has
 *            a(1)=a(2)=1 and a(k) = least integer > a(k-1) with a(k)+a(k-1)
 *            prime. Computed by walking the integers and generating A073627
 *            on the fly
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A158698_isp(uint64_t m)
{
    if (m < 2) return false;
    if (m < 4) return true;
    if ((m & 1) == 0) return false;
    for (uint64_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    uint64_t x = 1, cur = 1;
    uint64_t counted = 0;
    for (;; ++x) {
        if (x == cur) {
            uint64_t c = cur + 1;
            while (!A158698_isp(c + cur)) ++c;
            cur = c;
        } else {
            ++counted;
            if (counted == (uint64_t)n) return (seq_t)x;
        }
    }
}
