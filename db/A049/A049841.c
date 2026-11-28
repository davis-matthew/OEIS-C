/*
 * A049841  a(n) = Sum_{k=1..n} T(n,k), array T as in A049840.
 * https://oeis.org/A049841
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(n,k), where T(n,k) = n + T(k, n mod k),
 *            T(n,0) = 0 (A049840)
 * Range:     u8 n <= 12, u16 n <= 192, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t k = 1; k <= n; k++) {
        idx_t x = n, y = k;
        while (y != 0) {
            sum += (seq_t)x;
            idx_t t = x % y;
            x = y;
            y = t;
        }
    }
    return sum;
}
