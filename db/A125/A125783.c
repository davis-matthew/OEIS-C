/*
 * A125783  Column 3 of table A125781; also, equals column 1 of matrix power
 *          A091351^2.
 * https://oeis.org/A125783
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n+1} T(n+1,j)*T(j,1), i.e. column 1 of T^2
 *            where T = A091351 (T(n,0)=1; T(n,k)=Sum_{j=0..n-k}
 *            T(n-k,j)*T(j+k-1,k-1))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A125783_a(idx_t n)
{
    idx_t r = n + 1;
    idx_t W = r + 1;
    seq_t *T = mem_new(seq_t, (size_t)(W * W));
    idx_t i, k, j;
    for (i = 0; i <= r; ++i) {
        T[i * W] = (seq_t)1;
        for (k = 1; k <= i; ++k) {
            seq_t s = (seq_t)0;
            for (j = 0; j <= i - k; ++j)
                s += T[(i - k) * W + j] * T[(j + k - 1) * W + (k - 1)];
            T[i * W + k] = s;
        }
    }
    seq_t res = (seq_t)0;
    for (j = 1; j <= r; ++j)
        res += T[r * W + j] * T[j * W + 1];
    mem_free(T);
    return res;
}

seq_t a(idx_t n)
{
    return A125783_a(n);
}
