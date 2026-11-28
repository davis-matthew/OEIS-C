/*
 * A158786  Irregular triangle T(n, k) = A000032(n-2*k+1) if (n-2*k) mod 2 =
 *          0, otherwise 25*A000032(n-2*k), read by rows.
 * https://oeis.org/A158786
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = A000032(n-2k+1) if (n-2k) even, else 25*A000032(n-2k);
 *            row n has floor(n/2)+1 terms, rows start at n=0 with a(2) =
 *            T(0,0)
 * Range:     u8 n <= 10, u16 n <= 82, u32 n <= 442, u64 n <= 577,
 *            u128 n <= 577, big any n
 * Validated: full, pass, 576 terms through n = 577 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A000032_a(idx_t n)
{
    seq_t x = 2, y = 1, t;
    idx_t i;
    if (n == 0)
        return x;
    for (i = 1; i < n; i++) {
        t = x + y;
        x = y;
        y = t;
    }
    return y;
}

seq_t a(idx_t n)
{
    idx_t p = n - 2;
    idx_t m = 0;
    while ((m + 1) * (m + 2) <= p)
        m++;
    idx_t q = p - m * (m + 1);
    idx_t r, k;
    if (q < m + 1) {
        r = 2 * m;
        k = q;
    } else {
        r = 2 * m + 1;
        k = q - (m + 1);
    }
    idx_t d = r - 2 * k;
    if ((d & 1) == 0)
        return A000032_a(d + 1);
    return (seq_t)25 * A000032_a(d);
}
