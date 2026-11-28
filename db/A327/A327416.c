/*
 * A327416  a(n) = A156289(2*n, n).
 * https://oeis.org/A327416
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n) where T(m,1)=1, T(m,k)=0 for m<k, T(m,k) =
 *            (2k-1)*T(m-1,k-1) + k^2*T(m-1,k) (A156289); a(0)=1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 7, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return 1;
    size_t N = (size_t)n;
    seq_t *t = mem_new(seq_t, N + 2);
    if (!t)
        return 0;
    t[1] = 1;
    size_t rows = 2 * N;
    for (size_t m = 2; m <= rows; ++m) {
        size_t top = m < N ? m : N;
        for (size_t k = top; k >= 2; --k) {
            t[k] = (seq_t)(2 * k - 1) * t[k - 1] + (seq_t)(k * k) * t[k];
        }
        t[1] = 1;
    }
    seq_t result = t[N];
    mem_free(t);
    return result;
}
