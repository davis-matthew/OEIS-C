/*
 * A084117  Multiplicity of the factor (1+x+x^2) in the characteristic
 *          polynomial modulo 2 of the symmetric matrix with entries
 *          binomial(i+j,i), 0<=i,j<n.
 * https://oeis.org/A084117
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (n - A085015(n))/2, where A085015(0) = 0 and A085015(2^l
 *            - k) = (2^l + 2*(-1)^l)/3 - k + 2*A085015(k) for 0 <= k <=
 *            2^(l-1), l = ceil(log2(n))
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A085015_a(seq_t n)
{
    if (n == 0)
        return (seq_t)0;

    seq_t high = 1;
    int l = 0;
    while (high < n) {
        high <<= 1;
        ++l;
    }

    seq_t k = high - n;
    seq_t ak = A085015_a(k);

    seq_t temp = (l & 1) ? (high - 2) : (high + 2);
    seq_t term = temp / 3;

    return term + 2 * ak - k;
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    return (m - A085015_a(m)) / 2;
}
