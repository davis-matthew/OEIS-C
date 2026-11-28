/*
 * A368945  a(n) is the length of the central extent of width 0 for the
 *          symmetric representation of sigma, SRS(n), when that has an even
 *          number of parts otherwise -1.
 * https://oeis.org/A368945
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = 2*ceiling((n+1)/(s+1) - (s+1)/2) - 2, where s = position
 *            of the rightmost 1 in row n of A249223 if that row ends in 0;
 *            otherwise a(n) = -1
 * Range:     i8 n <= 80, i16 n <= 80, i32 n <= 80, i64 n <= 80, i128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long nn = (long long)n;
    long long sum = 0, s = 0;
    for (long long j = 1; j * (j + 1) / 2 <= nn; j++) {
        long long st = j * (j + 1) / 2;
        if ((nn - st) % j == 0) {
            if (j & 1) sum++; else sum--;
        }
        if (sum == 1) s = j;
    }
    if (sum != 0 || s == 0)
        return (seq_t)(-1);
    long long N = 2 * (nn + 1) - (s + 1) * (s + 1);
    long long D = 2 * (s + 1);
    long long c;
    if (N > 0) c = (N + D - 1) / D;
    else c = N / D;
    return (seq_t)(2 * c - 2);
}
