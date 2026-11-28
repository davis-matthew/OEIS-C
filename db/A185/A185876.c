/*
 * A185876  Fourth accumulation array of A051340, by antidiagonals.
 * https://oeis.org/A185876
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (4*n+5*k+11)*C(k+2,3)*C(n+3,4)/20, n,k>=1, read by
 *            antidiagonals: a(1)=T(1,1), a(2)=T(1,2), a(3)=T(2,1),
 * Range:     u8 n <= 12, u16 n <= 85, u32 n <= 881, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* smallest s with (s-1)*s/2 >= n */
    idx_t s = 2;
    while ((idx_t)((s - 1) * s / 2) < n) ++s;
    idx_t prev = (s - 2) * (s - 1) / 2;
    idx_t p = n - prev;      /* 1 <= p <= s-1 */
    idx_t r = p;             /* row index */
    idx_t c = s - p;         /* column index */

    seq_t R = (seq_t)r;
    seq_t C = (seq_t)c;

    seq_t c3 = (C + 2) * (C + 1) * C / 6;
    seq_t c4 = (R + 3) * (R + 2) * (R + 1) * R / 24;
    seq_t lin = 4 * R + 5 * C + 11;

    return c3 * c4 * lin / 20;
}
