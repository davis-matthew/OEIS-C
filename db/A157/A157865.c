/*
 * A157865  a(n) is the number of numbers of the form 4n+2 in A082542.
 * https://oeis.org/A157865
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{p prime : p in {4n+1, 4n+3}} + [n==0] (the prime 2 maps
 *            to 2 in A082542, as does 3; prime p=4k+1 or 4k+3 maps to 4k+2)
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A157865_isp(uint64_t m)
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
    uint64_t k = (uint64_t)n;
    seq_t r = 0;
    if (n == 0) r++;               /* prime 2 -> 2 */
    if (A157865_isp(4 * k + 1)) r++;
    if (A157865_isp(4 * k + 3)) r++;
    return r;
}
