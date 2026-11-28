/*
 * A176306  Triangle T(n,k) = 1 - A176304(k) - A176304(n-k) + A176304(n), read
 *          by rows.
 * https://oeis.org/A176306
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = 1 - A176304(k) - A176304(n-k) + A176304(n), A176304(n)
 *            = (-1)^n*n*A176304(n-1) - 1, A176304(0)=0; read by rows, flat
 *            index m maps to (n,k)
 * Range:     i8 n <= 15, i16 n <= 36, i32 n <= 91, i64 n <= 231,
 *            i128 n <= 595, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t m)
{
    idx_t r = 0, rem = m;
    while (rem > r) {
        rem -= r + 1;
        r++;
    }
    idx_t k = rem;
    idx_t k2 = r - k;
    seq_t f = 0;
    seq_t fk = 0, fk2 = 0;
    if (k == 0) fk = 0;
    if (k2 == 0) fk2 = 0;
    for (idx_t i = 1; i <= r; ++i) {
        if (i & 1) f = -(seq_t)i * f - 1;
        else f = (seq_t)i * f - 1;
        if (i == k) fk = f;
        if (i == k2) fk2 = f;
    }
    return (seq_t)1 - fk - fk2 + f;
}
