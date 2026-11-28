/*
 * A185391  a(n) = Sum_{k=0..n} A185390(n,k) * k.
 * https://oeis.org/A185391
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n+1)^(n+1) - A001865(n+1), where A001865(m) =
 *            Sum_{k=1..m} (m-1)!/(m-k)! * m^(m-k)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 15, u128 n <= 25,
 *            big any n
 * Validated: full, pass, 386 terms through n = 385 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n + 1;
    seq_t g = 1;
    seq_t p = 1;
    for (idx_t j = 1; j < n + 1; j++) {
        p *= m;
        g = p + (seq_t)j * g;
    }
    /* p = m^(m-1) now; m^m = p * m */
    seq_t full = p * m;
    return full - g;
}
