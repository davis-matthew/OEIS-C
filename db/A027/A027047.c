/*
 * A027047  a(n) = Sum_{k=0..2n-1} T(n,k) * T(n,k+1), with T given by A027023.
 * https://oeis.org/A027047
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-1} T(n,k)*T(n,k+1), T = A027023
 *            (T(n,0)=T(n,1)=T(n,2n)=1, T(n,2)=1 for n>=2,
 *            T(n,k)=T(n-1,k-3)+T(n-1,k-2)+T(n-1,k-1) for 3<=k<=2n-1)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 22, u128 n <= 42,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, 2 * N + 3);
    size_t i, k;
    seq_t sum = 0;

    row[0] = 1; row[1] = 1; row[2] = 1;
    for (i = 2; i <= N; ++i) {
        for (k = 2 * i - 1; k >= 3; --k)
            row[k] = row[k - 3] + row[k - 2] + row[k - 1];
        row[2 * i] = 1;
        row[0] = 1; row[1] = 1; row[2] = 1;
    }
    for (k = 0; k < 2 * N; ++k)
        sum += row[k] * row[k + 1];
    mem_free(row);
    return sum;
}
