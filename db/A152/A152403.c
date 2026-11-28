/*
 * A152403  Column 3 of triangle A152400.
 * https://oeis.org/A152403
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+3,3), where T = A152400: T(0,0)=1; T(r,k) =
 *            Sum_{j=0..r-k} T(r-k,j)*T(j+k-1,k-1) for r>=k>0; T(r,0) =
 *            Sum_{j=1..r} T(r,j)*T(j-1,0)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t R = (size_t)n + 4;  /* rows 0..n+3 */
    seq_t *T = mem_new(seq_t, R * R);
    T[0] = (seq_t)1;
    for (size_t r = 1; r < R; ++r) {
        for (size_t k = 1; k <= r; ++k) {
            seq_t sum = 0;
            for (size_t j = 0; j <= r - k; ++j)
                sum += T[(r - k) * R + j] * T[(j + k - 1) * R + (k - 1)];
            T[r * R + k] = sum;
        }
        seq_t s0 = 0;
        for (size_t j = 1; j <= r; ++j)
            s0 += T[r * R + j] * T[(j - 1) * R];
        T[r * R] = s0;
    }
    seq_t res = T[(size_t)(n + 3) * R + 3];
    mem_free(T);
    return res;
}
