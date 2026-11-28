/*
 * A160519  Range and record values of A088468.
 * https://oeis.org/A160519
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = A088468(0); a(n) = A088468(m) with m the (n-1)-th
 *            3-smooth number 2^i*3^j (A003586), i.e. the distinct values of
 *            A088468 in order. Code: F(a,b) = A088468(floor(m/(2^a*3^b))) =
 *            F(a+1,b)+F(a,b+1) while 2^a*3^b <= m, else F = A088468(0) = 1;
 *            answer F(0,0)
 * Range:     u8 n <= 36, u16 n <= 137, u32 n <= 537, u64 n <= 2113,
 *            u128 n <= 8388, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    idx_t k = n - 1;                       /* index into 3-smooth numbers */
    idx_t *e2 = (idx_t *)malloc((size_t)k * sizeof(idx_t));
    idx_t *e3 = (idx_t *)malloc((size_t)k * sizeof(idx_t));
    idx_t i2 = 0, i3 = 0, q;
    const double L2 = 0.69314718055994530942, L3 = 1.09861228866810969140;
    e2[0] = 0; e3[0] = 0;
    for (q = 1; q < k; q++) {
        idx_t a2 = e2[i2] + 1, b2 = e3[i2];
        idx_t a3 = e2[i3], b3 = e3[i3] + 1;
        if (a2 == a3 && b2 == b3) {
            e2[q] = a2; e3[q] = b2; i2++; i3++;
        } else {
            double v2 = (double)a2 * L2 + (double)b2 * L3;
            double v3 = (double)a3 * L2 + (double)b3 * L3;
            if (v2 < v3) { e2[q] = a2; e3[q] = b2; i2++; }
            else { e2[q] = a3; e3[q] = b3; i3++; }
        }
    }
    idx_t ei = e2[k - 1], ej = e3[k - 1];
    free(e2);
    free(e3);

    double target = (double)ei * L2 + (double)ej * L3;
    idx_t amax = (idx_t)((double)ei + (double)ej * 1.5849625007211562 + 2.0);
    idx_t bmax = (idx_t)((double)ej + (double)ei * 0.6309297535714574 + 2.0);
    idx_t W = bmax + 2;
    idx_t cells = (amax + 2) * W;
    seq_t *F = mem_new(seq_t, cells);
    idx_t x, y;
    for (x = 0; x < cells; x++) F[x] = (seq_t)1;
    for (x = amax + 1; x-- > 0; ) {
        for (y = bmax + 1; y-- > 0; ) {
            double v = (double)x * L2 + (double)y * L3;
            bool valid = (v <= target + 1e-9);
            if (valid) F[x * W + y] = F[(x + 1) * W + y] + F[x * W + y + 1];
        }
    }
    seq_t r = F[0];
    mem_free(F);
    return r;
}
