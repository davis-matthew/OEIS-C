/*
 * A186033  Hankel transform of A186032.
 * https://oeis.org/A186033
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = det( A186032(i+j) )_{0<=i,j<=n}, computed exactly with
 *            fraction-free Bareiss elimination with row pivoting, where
 *            A186032(m) = (-1)^A048881(m) = (-1)^(popcount(m) - v2(m+1))
 * Range:     i8 n <= 6, i16 n <= 14, i32 n <= 27, i64 n <= 30, i128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

/* Native builds (C): do the elimination in __int128 so that the products
   of two minors cannot overflow; the arbitrary-precision build (C++) uses
   seq_t directly. */
#ifdef __cplusplus
typedef seq_t A186033_t;
#else
typedef __int128 A186033_t;
#endif

static inline unsigned int A186032_popcount64(uint64_t x)
{
    unsigned int c = 0;
    while (x) {
        x &= x - 1;
        c++;
    }
    return c;
}

static inline int A186032_v2_uint64(uint64_t x)
{
    if (x == 0) return 64;
    int c = 0;
    while ((x & 1) == 0) {
        x >>= 1;
        c++;
    }
    return c;
}

static int A186032_s(uint64_t n)
{
    unsigned int pop = A186032_popcount64(n);
    int v2_n = A186032_v2_uint64(n + 1);
    int v2C = (int)pop - v2_n;
    return (v2C & 1) ? -1 : 1;
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n + 1;
    A186033_t *M = mem_new(A186033_t, m * m);
    size_t i, j, k;
    for (i = 0; i < m; i++)
        for (j = 0; j < m; j++)
            M[i * m + j] = (A186033_t)A186032_s((uint64_t)(i + j));

    int sign = 1;
    A186033_t prev = 1;
    int zero = 0;

    for (k = 0; k + 1 < m; k++) {
        if (M[k * m + k] == 0) {
            size_t r = k + 1;
            while (r < m && M[r * m + k] == 0) r++;
            if (r == m) { zero = 1; break; }
            for (j = 0; j < m; j++) {
                A186033_t t = M[k * m + j];
                M[k * m + j] = M[r * m + j];
                M[r * m + j] = t;
            }
            sign = -sign;
        }
        for (i = k + 1; i < m; i++) {
            for (j = k + 1; j < m; j++) {
                M[i * m + j] = (M[i * m + j] * M[k * m + k]
                                - M[i * m + k] * M[k * m + j]) / prev;
            }
            M[i * m + k] = 0;
        }
        prev = M[k * m + k];
    }

    seq_t result = 0;
    if (!zero) {
        A186033_t r = M[(m - 1) * m + (m - 1)];
        if (sign < 0) r = -r;
        result = (seq_t)r;
    }
    mem_free(M);
    return result;
}
