/*
 * A029706  Sum C(n,k)*b(k), k=1..n, where b(k) is given by A001861.
 * https://oeis.org/A029706
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = b(n+2)/2 - 1 = Sum_{k=1..n+2} 2^(k-1)*Stirling2(n+2,k) -
 *            1, where b = A001861 (e.g.f. exp(2*(exp(x)-1)))
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t N = n + 2;
    seq_t *S = mem_new(seq_t, (size_t)N + 2);
    S[0] = 1;
    for (idx_t i = 1; i <= N; i++) {
        for (idx_t k = i; k >= 1; k--) {
            S[k] = S[k] * (seq_t)k + S[k - 1];
        }
        S[0] = 0;
    }
    seq_t r = 0;
    for (idx_t k = N; k >= 1; k--) {
        r = r * 2 + S[k];
    }
    mem_free(S);
    return r - 1;
}
