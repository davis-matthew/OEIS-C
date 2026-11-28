/*
 * A180010  Triangle T(n,k) read by rows. Matrix inverse of A180009.
 * https://oeis.org/A180010
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T = M^(-1), where M = A180009 is the lower-triangular matrix
 *            with M(n,1) = mu(n), M(n,2) = M(n,1) - M(n-1,2), and M(n,k) =
 *            Sum_{i=1..k-1} (M(n-i,k-1) - M(n-i,k)) for k >= 3. Its diagonal
 *            entries are all +-1, so the inverse is computed by forward
 *            substitution: T(k,k) = 1/M(k,k), T(i,k) = -(Sum_{j=...
 * Range:     i8 n <= 79, i16 n <= 79, i32 n <= 79, i64 n <= 79, i128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   mem, mobius
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/mobius.h"

seq_t a(idx_t n)
{
    idx_t row = 1;
    idx_t cumulative = 1;
    while (cumulative < n)
    {
        ++row;
        cumulative += row;
    }
    idx_t col = n - (cumulative - row);

    size_t r = (size_t)row;
    size_t width = r + 1;
    size_t len = width * width;
    seq_t *M = mem_new(seq_t, len);
    seq_t *B = mem_new(seq_t, len);

#define IDX(i, k) ((size_t)(i) * width + (size_t)(k))

    for (size_t i = 1; i <= r; ++i)
    {
        M[IDX(i, 1)] = mobius((idx_t)i);
        if (i >= 2)
            M[IDX(i, 2)] = M[IDX(i, 1)] - M[IDX(i - 1, 2)];
        for (size_t k = 3; k <= i; ++k)
        {
            seq_t sum = 0;
            for (size_t j = 1; j <= k - 1; ++j)
            {
                if (i > j)
                    sum += M[IDX(i - j, k - 1)] - M[IDX(i - j, k)];
            }
            M[IDX(i, k)] = sum;
        }
    }

    /* invert lower-triangular M; diagonal entries are +-1, so 1/d == d */
    for (size_t k = 1; k <= r; ++k)
    {
        B[IDX(k, k)] = M[IDX(k, k)];
        for (size_t i = k + 1; i <= r; ++i)
        {
            seq_t s = 0;
            for (size_t j = k; j < i; ++j)
                s += M[IDX(i, j)] * B[IDX(j, k)];
            B[IDX(i, k)] = -(s * M[IDX(i, i)]);
        }
    }

    seq_t result = B[IDX(row, col)];
    mem_free(M);
    mem_free(B);
#undef IDX
    return result;
}
