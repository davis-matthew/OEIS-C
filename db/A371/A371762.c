/*
 * A371762  Triangle read by rows: the polynomial coefficients of the
 *          numerator of the rational solution of the linear recurrence
 *          equations of the rows of A371761.
 * https://oeis.org/A371762
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [x^k] of N(n)(x) = D(n)(x) * Sum_{j>=0} A371761(n,j)
 *            x^j (truncated to degree n), where D(n)(x) = Sum_{k=0..n} (-1)^k
 *            * |Stirling1(n+1,n+1-k)| * x^k; row n of A371761 is A(n,j),
 *            A(0,0)=1, A(m,k) = Sum_{j=0..k} C(k+[j>0],j+1)*A(m-1,k-j)
 * Range:     u8 n <= 18, u16 n <= 39, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t r = 0;
    while ((idx_t)(r + 1) * (idx_t)(r + 2) / 2 <= n) ++r;
    size_t kk = (size_t)(n - (idx_t)r * (idx_t)(r + 1) / 2);

    size_t W = r + 3;
    seq_t *B = mem_new(seq_t, W * W);
    seq_t *S = mem_new(seq_t, W * W);
    seq_t *prev = mem_new(seq_t, r + 2);
    seq_t *cur = mem_new(seq_t, r + 2);

    for (size_t i = 0; i <= r + 1; ++i) {
        B[i * W] = (seq_t)1;
        for (size_t j = 1; j <= i; ++j)
            B[i * W + j] = B[(i - 1) * W + j - 1] + (j <= i - 1 ? B[(i - 1) * W + j] : (seq_t)0);
    }

    /* unsigned Stirling numbers of first kind c(m,j) */
    S[0] = (seq_t)1;
    for (size_t m = 1; m <= r + 1; ++m)
        for (size_t j = 1; j <= m; ++j)
            S[m * W + j] = S[(m - 1) * W + j - 1] + (seq_t)(m - 1) * S[(m - 1) * W + j];

    prev[0] = (seq_t)1;
    for (size_t m = 1; m <= r; ++m) {
        for (size_t k = 0; k <= r; ++k) {
            seq_t sum = (seq_t)0;
            for (size_t j = 0; j <= k; ++j) {
                size_t top = k + (j > 0 ? 1 : 0);
                sum += B[top * W + j + 1] * prev[k - j];
            }
            cur[k] = sum;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }

    seq_t pos = (seq_t)0, neg = (seq_t)0;
    for (size_t i = 0; i <= kk; ++i) {
        seq_t d = S[(r + 1) * W + (r + 1 - i)];
        seq_t term = d * prev[kk - i];
        if (i & 1) neg += term; else pos += term;
    }
    seq_t res = pos - neg;

    mem_free(B);
    mem_free(S);
    mem_free(prev);
    mem_free(cur);
    return res;
}
