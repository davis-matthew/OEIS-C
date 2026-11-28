/*
 * A271343  Triangle read by rows: T(n,k) = A196020(n,k) - A266537(n,k), n>=1,
 *          k>=1.
 * https://oeis.org/A271343
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabf
 * Formula:   T(n,k) = A196020(n,k) - A266537(n,k), read by rows; row n has
 *            A003056(n) terms. A196020(n,k) = 2*((n-k(k+1)/2)/k)+1 if k |
 *            n-k(k+1)/2, else 0. A266537(n,k) = 4*((n-k(k+1))/(2k))+2 if
 *            n>=k(k+1) and 2k | n-k(k+1), else 0
 * Range:     i8 n <= 94, i16 n <= 94, i32 n <= 94, i64 n <= 94, i128 n <= 94,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 94 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t sum = 0;   /* terms in rows before r */
    idx_t r = 1;     /* current row */
    idx_t K = 1;     /* row length of row r: largest K with K(K+1)/2 <= r */
    for (;;) {
        while ((K + 1) * (K + 2) / 2 <= r) K++;
        if (sum + K >= n) break;
        sum += K;
        r++;
    }
    idx_t k = n - sum;
    seq_t v = 0;

    /* A196020 part */
    idx_t d1 = r - k * (k + 1) / 2;
    if (d1 % k == 0)
        v += (seq_t)2 * (seq_t)(d1 / k) + 1;

    /* A266537 part */
    idx_t st = k * (k + 1);
    if (r >= st) {
        idx_t d2 = r - st;
        if (d2 % (2 * k) == 0)
            v -= (seq_t)4 * (seq_t)(d2 / (2 * k)) + 2;
    }
    return v;
}
