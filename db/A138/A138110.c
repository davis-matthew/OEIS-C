/*
 * A138110  Table T(d,n) read column by column: the n-th term in the sequence
 *          of the d-th differences of A138112, d=0..4.
 * https://oeis.org/A138110
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabf, less
 * Formula:   a(5*m+d) = T(d,m), with T(0,m) = A138112(m) and T(d,m) =
 *            T(d-1,m+1) - T(d-1,m) for d = 1..4. A138112(n) = 3a(n-1) -
 *            4a(n-2) + 2a(n-3) - a(n-4), with a(0) = a(1) = a(2) = 0, a(3) =
 *            1, a(4) = 3
 * Range:     i8 n <= 60, i16 n <= 79, i32 n <= 79, i64 n <= 79, i128 n <= 79,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 79 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n / 5;
    int d = (int)(n % 5);
    seq_t *w = mem_new(seq_t, 5);
    w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 1; w[4] = 3;

    for (idx_t i = 0; i < m; ++i) {
        seq_t nx = 3 * w[4] - 4 * w[3] + 2 * w[2] - w[1];
        w[0] = w[1];
        w[1] = w[2];
        w[2] = w[3];
        w[3] = w[4];
        w[4] = nx;
    }

    for (int k = 1; k <= d; ++k) {
        for (int j = 0; j + k <= 4; ++j) {
            w[j] = w[j + 1] - w[j];
        }
    }

    seq_t res = w[0];
    mem_free(w);
    return res;
}
