/*
 * A167196  Triangle T(n,k) read by rows: matrix inverse of A106246.
 * https://oeis.org/A167196
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = C(n,k)*d(n-k) (0-based rows), where d(0)=1, d(1)=-2,
 *            d(m) = -(2*m*d(m-1) + m*(m-1)/2*d(m-2)); a(n) lists T by rows
 *            with offset 1
 * Range:     i8 n <= 10, i16 n <= 28, i32 n <= 46, i64 n <= 46, i128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m)
        r++;
    idx_t k = m - r * (r + 1) / 2;
    idx_t j = r - k;

    seq_t *d = mem_new(seq_t, (size_t)j + 2);
    d[0] = 1;
    d[1] = -2;
    for (idx_t i = 2; i <= j; i++) {
        seq_t t1 = (seq_t)2 * (seq_t)i * d[i - 1];
        seq_t t2 = ((seq_t)i * ((seq_t)i - 1) / 2) * d[i - 2];
        d[i] = -(t1 + t2);
    }
    seq_t dj = d[j];
    mem_free(d);
    return binomial(r, k) * dj;
}
