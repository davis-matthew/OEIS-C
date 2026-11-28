/*
 * A354452  Number of middle divisors of 2*n.
 * https://oeis.org/A354452
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of divisors d of 2n with n <= d^2 < 4n (middle
 *            divisors of 2n, A067742(2n)); found by direct scan of d
 * Range:     u8 n <= 32768, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32768 terms through n = 32768 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned __int128 N = (unsigned __int128)n;
    unsigned __int128 m = N * 2;
    unsigned __int128 hi = N * 4;
    uint64_t count = 0;
    for (unsigned __int128 d = 1; d * d < hi; ++d) {
        if (d * d >= N && m % d == 0) count++;
    }
    return (seq_t)count;
}
