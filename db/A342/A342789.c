/*
 * A342789  a(n) = runlength of n-th word in A342753.
 * https://oeis.org/A342789
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = runs in word w(n) of A342753; w(0) is empty, w(m) = b(m)
 *            w(c(m)), b(m) = [3|m], c(m) = (3|m) ? (m-1)/3 : (m-1)-(m-1)/3.
 *            Computed by walking the chain
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n;
    seq_t runs = 1;
    for (;;) {
        idx_t t = (m - 1) / 3;
        idx_t c = (m % 3 == 0) ? t : (m - 1) - t;
        if (c == 0) break;
        if ((m % 3 == 0) != (c % 3 == 0)) runs++;
        m = c;
    }
    return runs;
}
