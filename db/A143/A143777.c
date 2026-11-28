/*
 * A143777  Eigentriangle of triangle A022167: T(n,k) = A022167(n,k) *
 *          A125813(k).
 * https://oeis.org/A143777
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A022167(n,k)*A125813(k), where A022167(n,k) = [n,k]_3
 *            is the Gaussian binomial coefficient for q=3 (recurrence [n,k] =
 *            [n-1,k-1] + 3^k*[n-1,k]) and A125813(0)=1, A125813(m) =
 *            Sum_{j=0..m-1} [m-1,j]_3 * A125813(j); a(n) is T read by rows,
 *            offset 0
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 40, u64 n <= 72, u128 n <= 143,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;

    size_t R = (size_t)r;
    size_t K = (size_t)k;

    seq_t *p3   = mem_new(seq_t, R + 2);
    seq_t *row  = mem_new(seq_t, R + 2);
    seq_t *bell = mem_new(seq_t, R + 2);

    p3[0] = (seq_t)1;
    for (size_t i = 1; i <= R + 1; ++i)
        p3[i] = p3[i - 1] * (seq_t)3;

    row[0] = (seq_t)1;
    bell[0] = (seq_t)1;

    for (size_t i = 0; i < R; ++i) {
        /* row currently holds [i, j]; compute bell[i+1] if needed */
        if (i + 1 <= K) {
            seq_t s = (seq_t)0;
            for (size_t j = 0; j <= i; ++j)
                s += row[j] * bell[j];
            bell[i + 1] = s;
        }
        /* advance row to i+1 */
        row[i + 1] = (seq_t)0;
        for (size_t j = i + 1; j >= 1; --j)
            row[j] = row[j - 1] + p3[j] * row[j];
    }

    seq_t result = row[K] * bell[K];

    mem_free(p3);
    mem_free(row);
    mem_free(bell);
    return result;
}
