/*
 * A286727  Positions of 0 in A286063; complement of A286728.
 * https://oeis.org/A286727
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 3*k + 1 + t(k) + j, where k = floor((n-1)/2), j = (n-1)
 *            mod 2, and t(k) = A010060(k) is the Thue-Morse parity of the
 *            binary popcount of k
 * Range:     u8 n <= 170, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t k = m / 2;
    unsigned int j = (unsigned int)(m % 2);
    unsigned int t = 0;
    idx_t x = k;
    while (x) {
        t ^= 1;
        x &= x - 1;
    }
    return (seq_t)k * 3 + (seq_t)1 + (seq_t)t + (seq_t)j;
}
