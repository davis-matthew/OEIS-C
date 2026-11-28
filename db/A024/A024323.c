/*
 * A024323  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023531, t = (odd natural numbers).
 * https://oeis.org/A024323
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..floor((n+1)/2)} A023531(j)*(2*n-2*j+1), where
 *            A023531(j)=1 iff j=m(m+3)/2, m>=1 (j>=2)
 * Range:     u8 n <= 38, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t k = n / 2 + (n & 1);   /* floor((n+1)/2) */
    seq_t sum = 0;
    for (idx_t m = 1;; m++) {
        idx_t j = m * (m + 3) / 2;
        if (j > k) break;
        sum += (seq_t)2 * (seq_t)n - (seq_t)2 * (seq_t)j + 1;
    }
    return sum;
}
