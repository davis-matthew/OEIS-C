/*
 * A347765  a(n) is the concatenation of terms in the n-th row of triangle
 *          A237048.
 * https://oeis.org/A347765
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = decimal number whose digits are row n of A237048: digits
 *            d(k), k=1..A003056(n), with d(k)=1 if n - k(k+1)/2 is a
 *            nonnegative multiple of k, else 0
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 65, u64 n <= 230, u128 n <= 819,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t res = 0;
    for (idx_t k = 1; k * (k + 1) / 2 <= n; k++) {
        idx_t d = n - k * (k + 1) / 2;
        res = res * 10 + (seq_t)((d % k == 0) ? 1 : 0);
    }
    return res;
}
