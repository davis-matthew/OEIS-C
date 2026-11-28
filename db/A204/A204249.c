/*
 * A204249  Permanent of the n-th principal submatrix of A003057.
 * https://oeis.org/A204249
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = Sum_{k=0..n} k!*(n-k)!*E(n,k)*E(n,n-k), where E(n,k) =
 *            [x^k] Product_{j=1..n} (1+j*x)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 11, u128 n <= 18,
 *            big any n
 * Validated: full, pass, 234 terms through n = 233 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    long long N = (long long)n;
    seq_t *E = mem_new(seq_t, N + 2);
    seq_t *F = mem_new(seq_t, N + 2);
    E[0] = 1;
    for (long long j = 1; j <= N; j++) {
        for (long long k = j; k >= 1; k--) {
            E[k] = E[k] + (seq_t)j * E[k - 1];
        }
    }
    F[0] = 1;
    for (long long k = 1; k <= N; k++) F[k] = F[k - 1] * (seq_t)k;
    seq_t sum = 0;
    for (long long k = 0; k <= N; k++) {
        sum += F[k] * F[N - k] * E[k] * E[N - k];
    }
    mem_free(E);
    mem_free(F);
    return sum;
}
