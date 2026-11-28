/*
 * A349496  Numbers of the form 4*t^2-2 (A060626) when t >= 1 is an integer
 *          that is not a term in A001542.
 * https://oeis.org/A349496
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 4*t^2 - 2 where t is the n-th positive integer not in
 *            A001542 (0,2,12,70,408,...)
 * Range:     u8 n <= 7, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t t = (seq_t)n;
    seq_t p = 0, e = 2;   /* A001542 terms: 0, 2, 12, 70, ... */
    int i;
    for (i = 0; i < 100; i++) {
        if (e > t) break;
        t++;
        seq_t nx = 6 * e - p;
        p = e;
        e = nx;
    }
    return 4 * t * t - 2;
}
