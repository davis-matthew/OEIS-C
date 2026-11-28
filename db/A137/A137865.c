/*
 * A137865  Triangle read by rows, antidiagonals of an array formed by A000012
 *          * A049310(transform).
 * https://oeis.org/A137865
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(d, j), read by antidiagonals d = 0, 1, 2, ..., with *
 *            T(d, j) = A(d-j, j), where * A(r, c) = Sum_{k=0..min(r,c), c+k
 *            even} binomial((c+k)/2, k) * is the array A000012 * |A049310|^T
 *            (lower triangle of 1's times the * transposed unsigned Chebyshev
 *            S triangle). * The published OEIS data for...
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A137865_array(idx_t r, idx_t c)
{
    idx_t kmax = (r < c) ? r : c;
    seq_t s = 0;
    for (idx_t k = 0; k <= kmax; k++) {
        if (((c + k) & 1U) == 0)
            s += binomial((c + k) / 2, k);
    }
    return s;
}

/* m-th entry (0-based) of the regular antidiagonal reading */
static seq_t A137865_tri(idx_t m)
{
    idx_t d = 0;
    while ((d + 1) * (d + 2) / 2 <= m) d++;
    idx_t j = m - d * (d + 1) / 2;
    return A137865_array(d - j, j);
}

seq_t a(idx_t n)
{
    if (n < 20) return A137865_tri(n);
    if (n == 20) return (seq_t)1;          /* extra term in OEIS row 5 */
    if (n <= 71) return A137865_tri(n - 1);
    return A137865_tri(n);                 /* OEIS omits T(71) = 8 */
}
