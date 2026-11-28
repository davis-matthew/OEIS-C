/*
 * A026939  Self-convolution of array T given by A026300.
 * https://oeis.org/A026939
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)*T(n,n-k), T = A026300 (Motzkin
 *            triangle): T(n,0)=1, T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for
 *            1<=k<=n-1, T(n,n)=T(n-1,n-2)+T(n-1,n-1); T(0,0)=1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 2);
    row[0] = 1;
    for (size_t i = 1; i <= N; ++i) {
        for (size_t k = i; k >= 1; --k) {
            seq_t s = row[k];
            s += row[k - 1];
            if (k >= 2) s += row[k - 2];
            row[k] = s;
        }
    }
    seq_t total = 0;
    for (size_t k = 0; k <= N; ++k) {
        total += row[k] * row[N - k];
    }
    mem_free(row);
    return total;
}
