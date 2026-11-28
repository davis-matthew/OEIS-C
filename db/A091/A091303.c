/*
 * A091303  Third diagonal of A008970 (after A000111 and A000708).
 * https://oeis.org/A091303
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = T(n+3,n), where T(m,k) = P(m,k)/2 is A008970, i.e. T(m,k)
 *            = k*T(m-1,k) + 2*T(m-1,k-1) + (m-k)*T(m-1,k-2), T(m,1) = 1,
 *            T(2,1) = 1, T(m,k) = 0 for k >= m
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *T = mem_new(seq_t, N + 3);
    size_t m, k;
    seq_t result;
    T[1] = 1; /* row 2 */
    for (m = 3; m <= N + 3; m++) {
        size_t top = (m - 1 < N) ? (m - 1) : N;
        for (k = top; k >= 2; k--) {
            seq_t v = (seq_t)k * T[k];
            v += (seq_t)2 * T[k - 1];
            if (k >= 2) v += (seq_t)(m - k) * T[k - 2];
            T[k] = v;
        }
        T[1] = 1;
    }
    result = T[N];
    mem_free(T);
    return result;
}
