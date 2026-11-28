/*
 * A331796  E.g.f.: (exp(x) - 1) * exp(1 - exp(x)) / (2 - exp(x)).
 * https://oeis.org/A331796
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} Stirling2(n,k) * A000240(k), with A000240(0)
 *            = 0, A000240(1) = 1, A000240(k) = k*A000240(k-1) - (-1)^k*k
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 31,
 *            big any n
 * Validated: full, pass, 425 terms through n = 424 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t i, k;
    seq_t *S = mem_new(seq_t, N + 1);   /* Stirling2 row, in place */
    seq_t *D = mem_new(seq_t, N + 1);   /* A000240(k) */
    seq_t res = 0;

    D[0] = 0;
    if (N >= 1) D[1] = 1;
    for (k = 2; k <= N; k++) {
        seq_t t = D[k - 1] * (seq_t)k;
        if (k & 1) t += (seq_t)k;
        else t -= (seq_t)k;
        D[k] = t;
    }

    S[0] = 1;
    for (i = 1; i <= N; i++) {
        for (k = i; k >= 1; k--) {
            S[k] = S[k] * (seq_t)k + S[k - 1];
        }
        S[0] = 0;
    }

    for (k = 0; k <= N; k++) res += S[k] * D[k];

    mem_free(S);
    mem_free(D);
    return res;
}
