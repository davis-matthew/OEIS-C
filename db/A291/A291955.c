/*
 * A291955  Triangle read by rows: T(n,k) = T(n-k,k-1) - T(n-k,k+1) with
 *          T(0,0) = 1 for 0 <= k <= A003056(n).
 * https://oeis.org/A291955
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabf
 * Formula:   T(n,k) = T(n-k,k-1) - T(n-k,k+1), T(0,0) = 1, T(n,0) = 0 for n >
 *            0, 0 <= k <= A003056(n); entries outside the triangle are 0.
 *            Terms are read by rows
 * Range:     i8 n <= 189, i16 n <= 441, i32 n <= 1121, i64 n <= 3018,
 *            i128 n <= 8266, big any n
 * Validated: full, pass, 9982 terms through n = 9981 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static long long A291955_kmax(long long m)
{
    long long k = 0;
    while ((k + 1) * (k + 2) / 2 <= m) k++;
    return k;
}

seq_t a(idx_t n)
{
    /* locate row R and column c of flat index n */
    unsigned long long idx = (unsigned long long)n;
    long long R = 0;
    long long km = 0;
    unsigned long long len = 1;
    while (idx >= len) {
        idx -= len;
        R++;
        while ((km + 1) * (km + 2) / 2 <= R) km++;
        len = (unsigned long long)km + 1;
    }
    long long c = (long long)idx;
    long long W = km + 2;
    seq_t *T = mem_new(seq_t, (R + 1) * W);
    T[0] = 1;
    for (long long r = 1; r <= R; r++) {
        long long kr = A291955_kmax(r);
        for (long long k = 1; k <= kr; k++) {
            T[r * W + k] = T[(r - k) * W + (k - 1)] - T[(r - k) * W + (k + 1)];
        }
    }
    seq_t res = T[R * W + c];
    mem_free(T);
    return res;
}
