/*
 * A027295  a(n) = Sum_{k=0..m-1} T(n,k) * T(n,k+1), where m=n for n=0,1 and
 *          m=floor((n+3)/2) for n >= 2, and T given by A026022.
 * https://oeis.org/A027295
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..m-1} T(n,k)*T(n,k+1), m=n for n=1,
 *            m=floor((n+3)/2) for n>=2, T(n,k)=C(n,k)-C(n,k-4) (C(n,j)=0 for
 *            j<0), T = A026022
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"

static seq_t A027295_T(idx_t n, idx_t k) {
    seq_t v = binomial(n, k);
    if (k >= 4) v -= binomial(n, k - 4);
    return v;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    idx_t m = (n == 1) ? n : (n + 3) / 2;
    seq_t sum = 0;
    seq_t prev = A027295_T(n, 0);
    for (idx_t k = 0; k < m; ++k) {
        seq_t next = A027295_T(n, k + 1);
        sum += prev * next;
        prev = next;
    }
    return sum;
}
