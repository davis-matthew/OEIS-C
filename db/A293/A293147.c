/*
 * A293147  Triangle read by rows: coefficients of the characteristic
 *          polynomial of the n-th submatrix of A191898.
 * https://oeis.org/A293147
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = coefficient of x^k in det(A_r - x*I), where n = r(r+1)/2
 *            + k, 0<=k<=r, A_r = leading r X r submatrix of the symmetric
 *            array A191898 (T(n,1)=T(1,n)=1, T(n,k) = -Sum_{i=1..k-1}
 *            T(n-i,k) for n>=k); row 0 is the single term 0. Computed by
 *            Faddeev-LeVerrier (exact integer divisions)
 * Range:     i8 n <= 14, i16 n <= 44, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t cp_get(const seq_t *T, idx_t w, idx_t i, idx_t j)
{
    if (i < j) { idx_t t = i; i = j; j = t; }
    return T[(size_t)(i * w + j)];
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - r * (r + 1) / 2;
    if (r == 0) return (seq_t)0;

    idx_t w = r + 1;
    seq_t *T = mem_new(seq_t, (size_t)(w * w));
    for (idx_t i = 1; i <= r; ++i) {
        T[(size_t)(i * w + 1)] = (seq_t)1;
        for (idx_t j = 2; j <= i; ++j) {
            seq_t s = (seq_t)0;
            for (idx_t t = 1; t < j; ++t) s -= cp_get(T, w, i - t, j);
            T[(size_t)(i * w + j)] = s;
        }
    }

    /* Faddeev-LeVerrier on the r x r matrix (0-based internal indices) */
    seq_t *A  = mem_new(seq_t, (size_t)(r * r));
    seq_t *M  = mem_new(seq_t, (size_t)(r * r));
    seq_t *AM = mem_new(seq_t, (size_t)(r * r));
    seq_t *c  = mem_new(seq_t, (size_t)(r + 1));
    for (idx_t i = 0; i < r; ++i)
        for (idx_t j = 0; j < r; ++j) {
            A[(size_t)(i * r + j)] = cp_get(T, w, i + 1, j + 1);
            M[(size_t)(i * r + j)] = (i == j) ? (seq_t)1 : (seq_t)0;
        }
    c[(size_t)r] = (seq_t)1;
    for (idx_t s = 1; s <= r; ++s) {
        seq_t tr = (seq_t)0;
        for (idx_t i = 0; i < r; ++i)
            for (idx_t j = 0; j < r; ++j) {
                seq_t sum = (seq_t)0;
                for (idx_t l = 0; l < r; ++l)
                    sum += A[(size_t)(i * r + l)] * M[(size_t)(l * r + j)];
                AM[(size_t)(i * r + j)] = sum;
                if (i == j) tr += sum;
            }
        seq_t cc = -tr / (seq_t)s;
        c[(size_t)(r - s)] = cc;
        for (idx_t i = 0; i < r; ++i)
            for (idx_t j = 0; j < r; ++j) {
                seq_t v = AM[(size_t)(i * r + j)];
                if (i == j) v += cc;
                M[(size_t)(i * r + j)] = v;
            }
    }

    seq_t res = c[(size_t)k];
    if (r & 1) res = -res;
    mem_free(T); mem_free(A); mem_free(M); mem_free(AM); mem_free(c);
    return res;
}
