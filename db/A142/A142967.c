/*
 * A142967  Row sums of triangle A142963.
 * https://oeis.org/A142967
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{m=0..n-1} T(n,m), where T(n,0)=1, T(n,n-1)=2^(n-1),
 *            T(n,m) = (m+1)*T(n-1,m) + (4n-4m-2)*T(n-1,m-1) (A142963)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 1);
    row[0] = 1;
    seq_t p = 1; /* 2^(i-1) */
    for (size_t i = 2; i <= N; ++i) {
        p = p * 2;
        for (size_t m = i - 2; m >= 1; --m) {
            row[m] = (seq_t)(m + 1) * row[m]
                   + (seq_t)(4 * i - 4 * m - 2) * row[m - 1];
        }
        row[i - 1] = p;
    }
    seq_t sum = 0;
    for (size_t m = 0; m < N; ++m) sum += row[m];
    mem_free(row);
    return sum;
}
