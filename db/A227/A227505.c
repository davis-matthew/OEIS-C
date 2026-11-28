/*
 * A227505  Schroeder triangle sums: a(n) = A006603(n+3) - A006318(n+3) -
 *          A006319(n+2).
 * https://oeis.org/A227505
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A006603(n+3) - A006318(n+3) - A006319(n+2), where A006318
 *            = S has S(0)=1, S(1)=2, S(i) = S(i-1) + Sum_{k=0..i-1}
 *            S(k)*S(i-1-k); A006603(i) = S(i) - [i=1] + A006603(i-1) -
 *            A006603(i-2) - A006603(i-3); A006319(m) = S(m) - S(m-1)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t N = n + 3;
    size_t len = (size_t)N + 1;
    seq_t *S = mem_new(seq_t, len);
    seq_t *A = mem_new(seq_t, len);
    for (idx_t i = 0; i <= N; i++) {
        if (i == 0) {
            S[0] = 1;
        } else if (i == 1) {
            S[1] = 2;
        } else {
            seq_t t = S[i - 1];
            for (idx_t k = 0; k < i; k++)
                t += S[k] * S[i - 1 - k];
            S[i] = t;
        }
        seq_t u = S[i];
        if (i == 1) u -= 1;
        if (i >= 1) u += A[i - 1];
        if (i >= 2) u -= A[i - 2];
        if (i >= 3) u -= A[i - 3];
        A[i] = u;
    }
    seq_t r = A[N];
    r -= S[N];
    r += S[N - 2];
    r -= S[N - 1];
    mem_free(S);
    mem_free(A);
    return r;
}
