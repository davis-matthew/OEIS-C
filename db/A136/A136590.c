/*
 * A136590  Triangle of trinomial logarithmic coefficients: A027907(n,k) =
 *          Sum_{i=0..k} T(k,i)*n^i/k!.
 * https://oeis.org/A136590
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Bell transform of b(m)=A136591(m+1), b(m)=m!*(1 if
 *            (m+1)%3!=0 else -2); B(0,0)=1, B(m,k)=Sum_{i=1..m-k+1}
 *            C(m-1,i-1)*b(i-1)*B(m-i,k-1); a(n)=B(r,k) with n=r(r+1)/2+k
 * Range:     i8 n <= 21, i16 n <= 45, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"

seq_t a(idx_t n) {
    long long r = 0, k, m, i, j, W;
    idx_t rem = n;
    while (rem >= (idx_t)(r + 1)) { rem -= (idx_t)(r + 1); r++; }
    k = (long long)rem;
    W = r + 1;
    seq_t *fact = mem_new(seq_t, (size_t)W);
    seq_t *C = mem_new(seq_t, (size_t)(W * W));
    seq_t *B = mem_new(seq_t, (size_t)(W * W));
    seq_t res;
    fact[0] = 1;
    for (i = 1; i < W; i++) fact[i] = fact[i - 1] * (seq_t)i;
    for (m = 0; m < W; m++) {
        C[m * W + 0] = 1;
        for (j = 1; j <= m; j++)
            C[m * W + j] = C[(m - 1) * W + j - 1] + (j <= m - 1 ? C[(m - 1) * W + j] : (seq_t)0);
    }
    B[0] = 1;
    for (m = 1; m <= r; m++) {
        for (j = 1; j <= m; j++) {
            seq_t s = 0;
            for (i = 1; i <= m - j + 1; i++) {
                seq_t b = fact[i - 1];
                if (i % 3 == 0) b = b * (seq_t)(-2);
                s += C[(m - 1) * W + (i - 1)] * b * B[(m - i) * W + (j - 1)];
            }
            B[m * W + j] = s;
        }
    }
    res = B[r * W + k];
    mem_free(fact);
    mem_free(C);
    mem_free(B);
    return res;
}
