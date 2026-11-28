/*
 * A194860  Rectangular array, by antidiagonals: row n gives the positions of
 *          n in the fractal sequence A194859; an interspersion.
 * https://oeis.org/A194860
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A194859 index of the d-th row's entry equal to j, where d
 *            = ceil((sqrt(8n+1)-1)/2), j = n - d(d-1)/2; i.e. a(n) = d(d-1)/2
 *            + 1 + #{k<=d : {k e} < {j e}} (computed by direct counting)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t d = (idx_t)((sqrtl((long double)(8 * n + 1)) - 1) / 2);
    while (d > 1 && (d - 1) * d / 2 >= n) --d;
    while (d * (d + 1) / 2 < n) ++d;

    idx_t j = n - (d - 1) * d / 2;
    const long double e_val = 2.71828182845904523536028747135266249775724709369995L;
    long double fj = fmodl((long double)j * e_val, 1.0L);
    idx_t pos = 1;
    for (idx_t k = 1; k <= d; ++k) {
        long double fk = fmodl((long double)k * e_val, 1.0L);
        if (k != j && fk < fj) ++pos;
    }
    return (seq_t)((d - 1) * d / 2) + (seq_t)pos;
}
