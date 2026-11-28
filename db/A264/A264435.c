/*
 * A264435  Triangle read by rows, Bell transform of the complementary Bell
 *          numbers (A000587).
 * https://oeis.org/A264435
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Sum_{i=1..n-k+1} C(n-1,i-1)*b(i)*T(n-i,k-1), T(0,0)=1,
 *            T(n,0)=0 for n>0, with b(i) = A000587(i-1), where A000587(0)=1
 *            and A000587(m+1) = -Sum_{j=0..m} C(m,j)*A000587(j). a(n) is
 *            T(r,k) read by rows, n = r(r+1)/2 + k
 * Range:     i8 n <= 39, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    size_t w = (size_t)r + 2;
    seq_t *C = mem_new(seq_t, w * w);
    seq_t *T = mem_new(seq_t, w * w);
    seq_t *A = mem_new(seq_t, w);
    seq_t *b = mem_new(seq_t, w);
    size_t R = (size_t)r;
    size_t i, j, m, kk, nn;
    for (i = 0; i <= R; i++) {
        C[i * w] = 1;
        for (j = 1; j <= i; j++)
            C[i * w + j] = C[(i - 1) * w + j - 1] + (j <= i - 1 ? C[(i - 1) * w + j] : (seq_t)0);
    }
    A[0] = 1;
    for (m = 0; m < R; m++) {
        seq_t s = 0;
        for (j = 0; j <= m; j++) s += C[m * w + j] * A[j];
        A[m + 1] = -s;
    }
    for (j = 1; j <= R; j++) b[j] = A[j - 1];
    T[0] = 1;
    for (nn = 1; nn <= R; nn++) {
        for (kk = 1; kk <= nn; kk++) {
            seq_t s = 0;
            for (i = 1; i <= nn - kk + 1; i++) {
                seq_t t = T[(nn - i) * w + kk - 1];
                if (t == 0) continue;
                s += C[(nn - 1) * w + i - 1] * b[i] * t;
            }
            T[nn * w + kk] = s;
        }
    }
    seq_t res = T[R * w + (size_t)k];
    mem_free(C);
    mem_free(T);
    mem_free(A);
    mem_free(b);
    return res;
}
