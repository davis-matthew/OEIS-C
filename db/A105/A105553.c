/*
 * A105553  a(n) is the number of 1's in A103528(n) written in base 2.
 * https://oeis.org/A105553
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k in [1, n-1] with n == k (mod 2^k) (=
 *            popcount(A103528(n)) = A103318(n) - 1)
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t cnt = 0;
    if (n <= 1)
        return 0;
    for (uint64_t k = 1; k < 64 && k < n; ++k) {
        uint64_t mod = 1ULL << k;
        if (mod > n)
            break;
        if ((n % mod) == k)
            ++cnt;
    }
    return (seq_t)cnt;
}
