/*
 * A306905  a(n) = A306898(n)/2.
 * https://oeis.org/A306905
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A306898(n)/2 = Sum_{d|n} 2^(d-1)*phi(2*n/d)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 64, u128 n <= 128,
 *            big any n
 * Validated: full, pass, 3322 terms through n = 3322 (2026-11-26)
 * Helpers:   ipow_u64_idx, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/ipow_u64_idx.h"
#include "../utils/totient.h"

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t d = 1; d <= n; ++d) {
        if (n % d == 0) {
            sum += ipow_u64_idx(2, d - 1) * totient(2 * (n / d));
        }
    }
    return sum;
}
