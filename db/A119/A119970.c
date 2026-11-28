/*
 * A119970  Binomial transform of A119969.
 * https://oeis.org/A119970
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k>=0, 2*(2^k-1) <= n} C(n + m, 3*m) with m = 2^k-1
 *            (coefficient of x^n in Sum_k x^(2m)/(1-x)^(3m+1))
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 28, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n) {
    seq_t total = 0;
    for (unsigned k = 0; k < 63; ++k) {
        idx_t m = (((idx_t)1) << k) - 1;
        if (2 * m > n) break;
        total += binomial(n + m, 3 * m);
    }
    return total;
}
