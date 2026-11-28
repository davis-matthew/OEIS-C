/*
 * A129262  Triangle read by rows, A007318 * A115361.
 * https://oeis.org/A129262
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i>=0, (k+1)*2^i-1 <= n} binomial(n, (k+1)*2^i-1),
 *            0<=k<=n; a(m) = T(r,k) for m-1 = r(r+1)/2 + k (binomial
 *            transform of A115361)
 * Range:     u8 n <= 57, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n) {
    idx_t m = n - 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m)
        r++;
    idx_t k = m - r * (r + 1) / 2;

    seq_t sum = 0;
    idx_t step = k + 1;
    idx_t j = step;
    while (j - 1 <= r) {
        sum += binomial(r, j - 1);
        if (j > (idx_t)1 << 62)
            break;
        j <<= 1;
    }
    return sum;
}
