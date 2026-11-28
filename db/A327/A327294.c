/*
 * A327294  a(n) = (A325907(n) + 1) * (10^(2^(n-1)) - A325907(n)).
 * https://oeis.org/A327294
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A325907(n)+1)*(10^(2^(n-1)) - A325907(n)), where
 *            A325907(n) = ((-1)^n*Sum_{k=0..n-2} (-1)^k*10^(2^k) +
 *            10^(2^(n-1)) - ((-1)^n+3)/2)/3
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t sum_even = 0, sum_odd = 0;
    seq_t p = 10; /* 10^(2^k) */
    for (idx_t k = 0; k + 2 <= n; ++k) {
        if (k & 1) sum_odd += p; else sum_even += p;
        p = p * p;
    }
    /* now p = 10^(2^(n-1)) */
    seq_t num;
    if ((n & 1) == 0) {
        num = sum_even + p;
        num -= sum_odd;
        num -= 2;
    } else {
        num = p - sum_even;
        num += sum_odd;
        num -= 1;
    }
    seq_t A = num / 3;
    return (A + 1) * (p - A);
}
