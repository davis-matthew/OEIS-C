/*
 * A105627  Column 1 of triangle A105626.
 * https://oeis.org/A105627
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n+1} T(n+1,k)*S(k,1), where T = A105615 and S =
 *            sqrt(T) (S*S = T, unit diagonal), so a(n) = (T^(3/2))(n+1,1).
 *            T(n,n)=1, T(n,k) = 2(k+1)T(n,k+1) + Sum_{j=1..n-k-1}
 *            T(j,0)T(n,j+k+1); S(i,j) = (T(i,j) - Sum_{j<k<i}
 *            S(i,k)S(k,j))/2, S(i,i)=1. a(0)=1, a(1)=6
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 15, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static size_t A105627_tri(size_t i, size_t j) { return i * (i + 1) / 2 + j; }

seq_t a(idx_t n)
{
    static seq_t *vals = NULL;
    static size_t count = 0;

    if (vals != NULL && (size_t)n < count)
        return vals[(size_t)n];

    size_t want = (size_t)n + 1;
    if (want < count + count / 2) want = count + count / 2;
    if (want < 24) want = 24;

    size_t R = want + 1;              /* rows 0..R-1 */
    size_t sz = R * (R + 1) / 2;
    seq_t *T = mem_new(seq_t, sz);
    seq_t *S = mem_new(seq_t, sz);

    for (size_t r = 0; r < R; ++r) {
        T[A105627_tri(r, r)] = 1;
        for (size_t kk = r; kk-- > 0; ) {
            seq_t sum = 0;
            for (size_t j = 1; j + kk + 1 <= r; ++j)
                sum += T[A105627_tri(j, 0)] * T[A105627_tri(r, j + kk + 1)];
            seq_t term = T[A105627_tri(r, kk + 1)] * (seq_t)(2 * (kk + 1));
            T[A105627_tri(r, kk)] = term + sum;
        }
    }

    for (size_t i = 0; i < R; ++i)
        S[A105627_tri(i, i)] = 1;
    for (size_t d = 1; d < R; ++d) {
        for (size_t j = 0; j + d < R; ++j) {
            size_t i = j + d;
            seq_t s = 0;
            for (size_t k = j + 1; k < i; ++k)
                s += S[A105627_tri(i, k)] * S[A105627_tri(k, j)];
            S[A105627_tri(i, j)] = (T[A105627_tri(i, j)] - s) / 2;
        }
    }

    seq_t *nv = mem_new(seq_t, want);
    for (size_t m = 0; m < want; ++m) {
        seq_t s = 0;
        for (size_t k = 1; k <= m + 1; ++k)
            s += T[A105627_tri(m + 1, k)] * S[A105627_tri(k, 1)];
        nv[m] = s;
    }

    mem_free(T);
    mem_free(S);
    if (vals != NULL) mem_free(vals);
    vals = nv;
    count = want;
    return vals[(size_t)n];
}
