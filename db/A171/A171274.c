/*
 * A171274  Matrix inverse of A142458.
 * https://oeis.org/A171274
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   Sum_{j=k..n} T(n,j)*A142458(j,k) = delta(n,k); T(n,n)=1, T(n,k)
 *            = -Sum_{j=k+1..n} T(n,j)*A142458(j,k), where A142458(n,k)=1 if
 *            k=1 or k=n, else
 *            (3n-3k+1)*A142458(n-1,k-1)+(3k-2)*A142458(n-1,k)
 * Range:     i8 n <= 6, i16 n <= 10, i32 n <= 21, i64 n <= 36, i128 n <= 78,
 *            big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;

    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n) ++r;

    idx_t k0 = n - ((r - 1) * r) / 2;   /* column, 1-based */

    size_t w = (size_t)r + 1;
    seq_t *A = mem_new(seq_t, w * w);
    seq_t *T = mem_new(seq_t, w);

    for (size_t i = 1; i <= (size_t)r; ++i) {
        A[i * w + 1] = (seq_t)1;
        A[i * w + i] = (seq_t)1;
        for (size_t k = 2; k + 1 <= i; ++k) {
            seq_t c1 = (seq_t)(3 * (long long)i - 3 * (long long)k + 1) * A[(i - 1) * w + k - 1];
            seq_t c2 = (seq_t)(3 * (long long)k - 2) * A[(i - 1) * w + k];
            A[i * w + k] = c1 + c2;
        }
    }

    T[r] = (seq_t)1;
    for (size_t k = (size_t)r; k-- > 1; ) {
        seq_t s = (seq_t)0;
        for (size_t j = k + 1; j <= (size_t)r; ++j)
            s += T[j] * A[j * w + k];
        T[k] = -s;
    }

    seq_t res = T[(size_t)k0];
    mem_free(A);
    mem_free(T);
    return res;
}
