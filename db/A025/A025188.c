/*
 * A025188  a(n) = T(2n,n+1), where T is the array defined in A025177.
 * https://oeis.org/A025188
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n+1) = A(2n,n+1) - A(2n-1,n), where A(m,k) =
 *            [x^k](1+x+x^2)^m = Sum_{i=0..floor(k/2)}
 *            binomial(m,i)*binomial(m-i,k-2i) (A025177 first difference of
 *            the trinomial array A027907)
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"

static seq_t A025188_tri(idx_t m, idx_t k) {
    seq_t sum = 0;
    if (k > 2 * m) return 0;
    for (idx_t i = 0; 2 * i <= k; ++i) {
        idx_t kk = k - 2 * i;
        if (i > m || kk > m - i) continue;
        sum += binomial(m, i) * binomial(m - i, kk);
    }
    return sum;
}

seq_t a(idx_t n) {
    return A025188_tri(2 * n, n + 1) - A025188_tri(2 * n - 1, n);
}
