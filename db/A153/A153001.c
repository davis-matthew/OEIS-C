/*
 * A153001  Rows of A152980 when written as a triangle converge to this
 *          sequence.
 * https://oeis.org/A153001
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A152980(n+1) + 2*A152980(n), where A152980 has g.f. (1 +
 *            x) * Product_{k>=1} (1 + x^(2^k-1) + 2*x^(2^k))
 * Range:     u8 n <= 57, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 64 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A152980_a(idx_t n)
{
    size_t len = (size_t)n + 1;
    seq_t *coeff = mem_new(seq_t, len);
    if (!coeff) return 0;

    coeff[0] = 1;
    if (n >= 1) coeff[1] = 1;

    for (idx_t m = 2; m - 1 <= n; m <<= 1) {
        seq_t *newcoeff = mem_new(seq_t, len);
        if (!newcoeff) {
            mem_free(coeff);
            return 0;
        }
        for (idx_t i = 0; i <= n; ++i) {
            seq_t c = coeff[i];
            if (c == 0) continue;
            newcoeff[i] += c;
            idx_t s1 = i + (m - 1);
            if (s1 <= n) newcoeff[s1] += c;
            idx_t s2 = i + m;
            if (s2 <= n) {
                seq_t two_c = c + c;
                newcoeff[s2] += two_c;
            }
        }
        mem_free(coeff);
        coeff = newcoeff;
    }

    seq_t result = coeff[n];
    mem_free(coeff);
    return result;
}

seq_t a(idx_t n)
{
    seq_t x1 = A152980_a(n + 1);
    seq_t x0 = A152980_a(n);
    return x1 + x0 + x0;
}
