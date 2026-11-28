/*
 * A120475  a(n) = Sum_{m=1..n} A000045(m)*(A004001(m+1) - 2*A004001(m) +
 *          A004001(m-1)).
 * https://oeis.org/A120475
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{m=1..n} A000045(m)*(A004001(m+1) - 2*A004001(m) +
 *            A004001(m-1)), with A004001(0) = 0
 * Range:     i8 n <= 12, i16 n <= 24, i32 n <= 42, i64 n <= 42, i128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t len = n + 2;
    idx_t *c = (idx_t *)malloc((size_t)(len + 1) * sizeof(idx_t));
    idx_t i;
    c[0] = 0;
    c[1] = 1;
    c[2] = 1;
    for (i = 3; i <= n + 1; i++) {
        idx_t p = c[i - 1];
        c[i] = c[p] + c[i - p];
    }
    seq_t fa = 0, fb = 1; /* F(m-1), F(m) */
    seq_t sum = 0;
    for (i = 1; i <= n; i++) {
        seq_t d = (seq_t)c[i + 1] - (seq_t)2 * (seq_t)c[i] + (seq_t)c[i - 1];
        sum += fb * d;
        seq_t t = fa + fb;
        fa = fb;
        fb = t;
    }
    free(c);
    return sum;
}
