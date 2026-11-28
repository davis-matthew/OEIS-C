/*
 * A024372  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [ (n+1)/2 ],
 *          s = A023532, t = (odd natural numbers).
 * https://oeis.org/A024372
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*(2*(n+1-i)-1), k = floor((n+1)/2), s(i)
 *            = A023532(i) = 0 if i = m*(m+3)/2 else 1
 * Range:     u8 n <= 21, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t k = (n + 1) / 2;
    seq_t sum = 0;
    idx_t m = 1;
    idx_t z = 2; /* next index where s = 0: m*(m+3)/2 */
    for (idx_t i = 1; i <= k; i++) {
        if (i == z) {
            m++;
            z = m * (m + 3) / 2;
            continue;
        }
        sum += (seq_t)2 * (seq_t)(n - i) + 1;
    }
    return sum;
}
