/*
 * A152490  Determinants of first 4x4 part of A051731 whose columns has been
 *          shifted with sequence A152489.
 * https://oeis.org/A152490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, full, sign
 * Formula:   a(n) = det(M), where M[i][k] = A051731(i+s_k, k) = [k | (i+s_k)]
 *            for 1 <= i,k <= 4, with the column shifts read as mixed-radix
 *            digits of n-1 (radices 1,2,3,4; the last column changes
 *            fastest): s_4 = (n-1) mod 4, s_3 = floor((n-1)/4) mod 3, s_2 =
 *            floor((n-1)/12) mod 2, s_1 = 0. Shifting column k u...
 * Range:     i8 n <= 24, i16 n <= 24, i32 n <= 24, i64 n <= 24, i128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned long long t = (unsigned long long)((n - 1) % 24);
    int s[4];
    s[3] = (int)(t % 4);
    t /= 4;
    s[2] = (int)(t % 3);
    t /= 3;
    s[1] = (int)(t % 2);
    s[0] = 0;

    int m[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            int r = i + 1 + s[j];      /* row of A051731 shown at position i */
            int k = j + 1;             /* column of A051731 */
            m[i][j] = (k <= r && r % k == 0) ? 1 : 0;
        }

    int total = 0;
    for (int p0 = 0; p0 < 4; p0++)
        for (int p1 = 0; p1 < 4; p1++) {
            if (p1 == p0) continue;
            for (int p2 = 0; p2 < 4; p2++) {
                if (p2 == p0 || p2 == p1) continue;
                int p3 = 6 - p0 - p1 - p2;
                int pm[4];
                pm[0] = p0; pm[1] = p1; pm[2] = p2; pm[3] = p3;
                int inv = 0;
                for (int x = 0; x < 4; x++)
                    for (int y = x + 1; y < 4; y++)
                        if (pm[x] > pm[y]) inv++;
                int prod = m[0][p0] * m[1][p1] * m[2][p2] * m[3][p3];
                total += (inv & 1) ? -prod : prod;
            }
        }
    return (seq_t)total;
}
