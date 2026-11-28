/*
 * A178535  Matrix inverse of A178534.
 * https://oeis.org/A178535
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) is the lower-triangular matrix inverse of A178534 (unit
 *            diagonal), read by rows: S(n,n) = 1, S(n,k) = -Sum_{j=k..n-1}
 *            T(n,j)*S(j,k), where T is A178534 with T(n,1) = Fibonacci(n+1)
 *            and T(n,k) = Sum_{i=1..k-1} (T(n-i,k-1) - T(n-i,k)) for k>1
 * Range:     i8 n <= 91, i16 n <= 91, i32 n <= 91, i64 n <= 91, i128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static size_t A178535_pos(size_t n, size_t k) { return n * (n - 1) / 2 + (k - 1); }

seq_t a(idx_t n)
{
    static seq_t *S = NULL;
    static size_t rows = 0;

    if (n == 0) return (seq_t)0;

    size_t r = 1;
    while ((idx_t)r * (r + 1) / 2 < n) r++;

    if (r > rows) {
        size_t R = r;
        size_t tot = R * (R + 1) / 2;
        seq_t *T = mem_new(seq_t, tot + 1);
        seq_t *Sn = mem_new(seq_t, tot + 1);
        seq_t f0 = 0, f1 = 1; /* f1 = F(m) at m=1 */
        for (size_t m = 1; m <= R; m++) {
            seq_t f2 = f0 + f1; /* F(m+1) */
            T[A178535_pos(m, 1)] = f2;
            f0 = f1; f1 = f2;
            for (size_t k = 2; k <= m; k++) {
                seq_t s1 = 0, s2 = 0;
                for (size_t i = 1; i < k; i++) {
                    size_t mm = m - i;
                    if (mm >= k - 1) s1 += T[A178535_pos(mm, k - 1)];
                    if (mm >= k) s2 += T[A178535_pos(mm, k)];
                }
                T[A178535_pos(m, k)] = s1 - s2;
            }
        }
        for (size_t m = 1; m <= R; m++) {
            for (size_t k = 1; k <= m; k++) {
                if (k == m) { Sn[A178535_pos(m, k)] = 1; continue; }
                seq_t s = 0;
                for (size_t j = k; j < m; j++)
                    s += T[A178535_pos(m, j)] * Sn[A178535_pos(j, k)];
                Sn[A178535_pos(m, k)] = -s;
            }
        }
        mem_free(T);
        if (S) mem_free(S);
        S = Sn;
        rows = R;
    }

    size_t col = (size_t)(n - (idx_t)(r - 1) * r / 2);
    return S[A178535_pos(r, col)];
}
