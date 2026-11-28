/*
 * A025185  a(n) = T(3n,n), where T is the array defined in A025177.
 * https://oeis.org/A025185
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(3n,n) = A(3n,n) - A(3n-1,n-1) for n>=1, a(0)=1, where
 *            A(N,K) = Sum_{i=0..floor(K/2)} binomial(N,i)*binomial(N-i,K-2i)
 *            (trinomial coefficient, A027907)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/binomial.h"

static seq_t A025185_tri(idx_t N, idx_t K) {
    seq_t sum = 0;
    for (idx_t i = 0; 2 * i <= K; ++i) {
        idx_t kk = K - 2 * i;
        if (kk > N - i) continue;
        sum += binomial(N, i) * binomial(N - i, kk);
    }
    return sum;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    return A025185_tri(3 * n, n) - A025185_tri(3 * n - 1, n - 1);
}
