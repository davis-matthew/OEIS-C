/*
 * A157603  Triangle read by rows: T(n,k) = 1 for k <= n/2, T(n,k)=A055248
 *          otherwise.
 * https://oeis.org/A157603
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(r,m) = 1 if 2m < r, else Sum_{k=m..r} binomial(r,k) (A055248);
 *            a(n) = T(r,m), r = row, m = n - r(r+1)/2
 * Range:     u8 n <= 49, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include "../utils/binomial.h"

static idx_t A157603_row(idx_t n)
{
    idx_t r = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) * 0.5);
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    while (r * (r + 1) / 2 > n) --r;
    return r;
}

seq_t a(idx_t n)
{
    idx_t r = A157603_row(n);
    idx_t m = n - r * (r + 1) / 2;
    if (2 * m < r) return (seq_t)1;
    seq_t c = binomial(r, m);
    seq_t sum = c;
    for (idx_t k = m; k < r; ++k)
    {
        c = c * (seq_t)(r - k) / (seq_t)(k + 1);
        sum += c;
    }
    return sum;
}
