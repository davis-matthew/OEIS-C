/*
 * A026966  Self-convolution of array T given by A026637.
 * https://oeis.org/A026966
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)^2, where T is the triangle A026637
 *            (T(n,0)=T(n,n)=1, T(n,1)=T(n,n-1)=floor((3n-1)/2),
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) for 2<=k<=n-2, n>=4)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 17, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t result = 0;
    for (size_t r = 0; r <= N; ++r) {
        if (r >= 4) {
            for (size_t k = r - 2; k >= 2; --k)
                row[k] = row[k - 1] + row[k];
        }
        row[0] = 1;
        row[r] = 1;
        if (r >= 1) {
            seq_t v = ((seq_t)3 * (seq_t)r - 1) / 2;
            row[1] = v;
            row[r - 1] = v;
            row[r] = 1;
        }
        if (r == N) {
            for (size_t k = 0; k <= r; ++k)
                result += row[k] * row[k];
        }
    }
    mem_free(row);
    return result;
}
