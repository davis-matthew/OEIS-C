/*
 * A128258  Moebius transform of A128229.
 * https://oeis.org/A128258
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   a(n) = A054525 * A128229 (matrix product of triangles); T(r,c) =
 *            [c|r]*mu(r/c) + c*[(c+1)|r]*mu(r/(c+1)), read by rows
 * Range:     i8 n <= 55, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mobius
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mobius.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n)
        ++r;
    idx_t c = n - (r * (r - 1)) / 2;
    seq_t res = 0;
    if (r % c == 0)
        res += mobius(r / c);
    if (c + 1 <= r && r % (c + 1) == 0)
        res += (seq_t)c * mobius(r / (c + 1));
    return res;
}
