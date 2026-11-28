/*
 * A338357  First differences of A283312.
 * https://oeis.org/A338357
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = b(n+1) - b(n), where b = A283312 is built as: 1, 2, 4,
 *            then for each o >= 3 not of the form 2p (p = 1 or prime): emit
 *            o, and also 2o if o is prime
 * Range:     i8 n <= 143, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    uint64_t need = (uint64_t)n + 2;
    uint64_t L = (uint64_t)n + 10;
    char *comp = (char *)calloc(L + 1, 1);
    uint64_t *b = (uint64_t *)malloc((need + 2) * sizeof(uint64_t));
    uint64_t cnt = 0, i, j, o;
    seq_t r;
    comp[0] = 1; comp[1] = 1;
    for (i = 2; i * i <= L; i++)
        if (!comp[i])
            for (j = i * i; j <= L; j += i) comp[j] = 1;
    b[cnt++] = 1; b[cnt++] = 2; b[cnt++] = 4;
    for (o = 3; cnt < need && o <= L; o++) {
        if ((o & 1) == 0) {
            uint64_t h = o / 2;
            if (h == 1 || !comp[h]) continue;
        }
        b[cnt++] = o;
        if (!comp[o]) b[cnt++] = 2 * o;
    }
    r = (seq_t)b[n] - (seq_t)b[n - 1];
    free(comp);
    free(b);
    return r;
}
