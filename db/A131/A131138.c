/*
 * A131138  a(n)=log_3(A131137(n)).
 * https://oeis.org/A131138
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(0) = 0; a(n) = (n + 1 + s_3(n-1))/2 for n >= 1, where s_3(m)
 *            is the sum of the base-3 digits of m
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    idx_t m = n - 1;
    idx_t sum = 0;
    while (m) {
        sum += m % 3;
        m /= 3;
    }

    return (seq_t)((n + 1 + sum) / 2);
}
