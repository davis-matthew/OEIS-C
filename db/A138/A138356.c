/*
 * A138356  Moment sequence of t^2 coefficient in det(tI-A) for random matrix
 *          A in USp(4).
 * https://oeis.org/A138356
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n}
 *            binomial(n,i)*2^(n-i)*(A126120(i)*A126120(i+2) - A126120(i+1)^2)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 18, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   binomial, catalan, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/catalan.h"
#include "../utils/binomial.h"
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    for (idx_t i = 0; i <= n; i++) {
        seq_t w = binomial(n, i) * pow2(n - i);
        if ((i & 1) == 0) {
            idx_t k = i >> 1;
            pos += w * (catalan(k) * catalan(k + 1));
        } else {
            idx_t k = (i + 1) >> 1;
            seq_t c = catalan(k);
            neg += w * (c * c);
        }
    }
    return pos - neg;
}
