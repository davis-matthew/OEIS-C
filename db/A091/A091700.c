/*
 * A091700  Matrix square of triangle A063967.
 * https://oeis.org/A091700
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A091700 = A063967^2 (matrix square of the lower triangle), i.e.
 *            M(r,k) = Sum_{j=k..r} T(r,j)*T(j,k), where T(n,k) =
 *            T(n-1,k)+T(n-2,k)+T(n-1,k-1)+T(n-2,k-1), T(0,0)=1; a(n) is M
 *            read by rows
 * Range:     u8 n <= 14, u16 n <= 45, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    size_t R = (size_t)r + 1;
    seq_t *T = mem_new(seq_t, R * R);
    T[0] = (seq_t)1;
    for (size_t i = 1; i < R; i++) {
        for (size_t j = 0; j <= i; j++) {
            seq_t v = 0;
            if (j <= i - 1) v += T[(i - 1) * R + j];
            if (i >= 2 && j <= i - 2) v += T[(i - 2) * R + j];
            if (j >= 1) {
                v += T[(i - 1) * R + j - 1];
                if (i >= 2) v += T[(i - 2) * R + j - 1];
            }
            T[i * R + j] = v;
        }
    }
    seq_t s = 0;
    for (size_t j = (size_t)k; j <= (size_t)r; j++)
        s += T[(size_t)r * R + j] * T[j * R + (size_t)k];
    mem_free(T);
    return s;
}
